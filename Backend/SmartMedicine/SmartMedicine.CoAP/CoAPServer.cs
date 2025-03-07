using System.Net;
using CoAPNet;
using CoAPNet.Options;
using CoAPNet.Server;
using CoAPNet.Udp;
using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.DependencyInjection;
using Microsoft.Extensions.Logging;
using Microsoft.Extensions.Options;
using SmartMedicine.Domain.Decoder;
using SmartMedicine.Domain.Models;
using SmartMedicine.Infrastructure.Database;
using SmartMedicine.Infrastructure.Options;

namespace SmartMedicine.CoAP;

public class CoAPServer
{

    public static async Task Start(ILogger logger, IServiceProvider scope)
    {
        // Create a resource handler.
        CoapResourceHandler handler = new();

        handler.Resources.Add(new SmartMedicineResource(scope));

        // Create a new CoapServer
        CoapServer coapServer = new(new CoapUdpTransportFactory());

        // Listen to all ip address and subscribe to multicast requests.
        await coapServer.BindTo(new CoapUdpEndPoint(IPAddress.Any, Coap.Port) { JoinMulticast = true });

        // Start our server.
        await coapServer.StartAsync(handler, CancellationToken.None);

        logger.LogInformation("CoAP Server Started.");
    }

    private class SmartMedicineResource(IServiceProvider services) : CoapResource("home/query")
    {

        public override async Task<CoapMessage> GetAsync(CoapMessage request,
            ICoapConnectionInformation connectionInformation)
        {
            using IServiceScope scope = services.CreateScope();

            ILogger<CoAPServer> logger = scope.ServiceProvider.GetRequiredService<ILogger<CoAPServer>>();

            string hexString = BitConverter.ToString(request.Payload).Replace("-", "");
            logger.LogInformation("Received a GET request with payload: {payload}", hexString);
            logger.LogInformation("Payload length: {length}", hexString.Length);

            try
            {
                PlateMessageDecoder.DecodeData(request.Payload, out int imei, out PlateData plateData);

                logger.LogInformation(
                    "IMEI: {imei}, Date: {date}, Light: {light}, Temperature: {temperature}, Humidity: {humidity}, Battery: {battery}, GForce: {gForce}",
                    imei, plateData.Time, plateData.Light, plateData.Temperature, plateData.Humidity,
                    plateData.BatteryPercentage, plateData.GForce);

                SmartMedicineDbContext dbContext = scope.ServiceProvider.GetRequiredService<SmartMedicineDbContext>();

                Plate? plate = await dbContext.Plates
                    .Include(p => p.Group)
                    .ThenInclude(g => g.Threshold)
                    .FirstOrDefaultAsync(p => p.IMEI == imei.ToString());

                if (plate is null)
                {
                    //Create a new plate with plate group id 1 and provided data
                    plate = new Plate
                    {
                        Name = "Plate " + imei,
                        Description = "This is a new plate created by the CoAP server.",
                        IMEI = imei.ToString(),
                        PlateGroupId = 1
                    };

                    await dbContext.Plates.AddAsync(plate);
                    await dbContext.SaveChangesAsync();

                    plate = await dbContext.Plates
                        .Include(p => p.Group)
                        .ThenInclude(g => g.Threshold)
                        .FirstOrDefaultAsync(p => p.IMEI == imei.ToString());

                    logger.LogInformation("New plate created with IMEI: \'{imei}\'", imei);
                }
                else
                {
                    logger.LogInformation("Plate found with name: \'{name}\'", plate.Name);
                }

                Thresholds breached = GenerateBreachedThresholds(plate, plateData, out byte response);
                
                //check if the plate should be identified
                if (plate.Identify)
                {
                    response = (byte)(response | 0x01);
                }


                // ReSharper disable once NullCoalescingConditionIsAlwaysNotNullAccordingToAPIContract
                plateData.BreachedThresholds = breached;
                plate.Data ??= [];
                plate.Data.Add(plateData);

                if (breached != 0)
                {
                    PlateGroupThreshold threshold = plate.Group.Threshold;
                    AddAlarmIfBreached(breached, Thresholds.MinBatteryPercentage, plateData.BatteryPercentage, threshold.BatteryPercentageMin, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MaxBatteryPercentage, plateData.BatteryPercentage, threshold.BatteryPercentageMax, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MinLight, plateData.Light, threshold.LightMin, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MaxLight, plateData.Light, threshold.LightMax, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MinGForce, plateData.GForce, threshold.GForceMin, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MaxGForce, plateData.GForce, threshold.GForceMax, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MinTemperature, plateData.Temperature, threshold.TemperatureMin, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MaxTemperature, plateData.Temperature, threshold.TemperatureMax, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MinHumidity, plateData.Humidity, threshold.HumidityMin, plateData.Time, plate);
                    AddAlarmIfBreached(breached, Thresholds.MaxHumidity, plateData.Humidity, threshold.HumidityMax, plateData.Time, plate);
                }

                IOptions<DataRetentionSettings> dataRetentionSettings =
                    scope.ServiceProvider.GetRequiredService<IOptions<DataRetentionSettings>>();

                // Delete all data older than the data retention days. Not just from this plate, but from all plates.
                long cutoffDate = DateTimeOffset.UtcNow.AddDays(-dataRetentionSettings.Value.DataRetentionDays)
                    .ToUnixTimeSeconds();
                long dateNow = DateTimeOffset.UtcNow.ToUnixTimeSeconds();
                logger.LogInformation("Deleting all data older than {cutoffDate}", cutoffDate);
                List<PlateData> oldData = await dbContext.PlateData
                    .Where(e => e.Time < cutoffDate && e.Time > dateNow)
                    .ToListAsync();

                dbContext.PlateData.RemoveRange(oldData);

                await dbContext.SaveChangesAsync();

                logger.LogInformation("Response: {response}", Convert.ToString(response, 2).PadLeft(8, '0'));

                return new CoapMessage
                {
                    Code = CoapMessageCode.Content,
                    Payload = [response],
                    Options =
                    {
                        new ContentFormat(ContentFormatType.ApplicationOctetStream)
                    }
                };
            }
            catch (Exception e)
            {
                logger.LogError(e, "Failed to decode the payload.");
                return new CoapMessage
                {
                    Code = CoapMessageCode.BadRequest
                };
            }
        }
    }

    private static void AddAlarmIfBreached(Thresholds breached, Thresholds threshold, double value, double thresholdValue,
        long epochDateTime, Plate plate)
    {
        // ReSharper disable once NullCoalescingConditionIsAlwaysNotNullAccordingToAPIContract
        plate.Alarms ??= [];

        if ((breached & threshold) == threshold)
        {
            plate.Alarms.Add(new PlateAlarm
            {
                PlateId = plate.Id,
                Time = epochDateTime,
                Value = value,
                Threshold = thresholdValue,
                BreachedThreshold = threshold
            });
        }
    }

    private static Thresholds GenerateBreachedThresholds(Plate plate, PlateData plateData, out byte response)
    {
        response = 0;
        Thresholds breached = 0;
        double light = plateData.Light;
        double temperature = plateData.Temperature;
        double humidity = plateData.Humidity;
        double battery = plateData.BatteryPercentage;
        double gForce = plateData.GForce;

        if (plate.Group.Threshold.LightMin > light || plate.Group.Threshold.LightMax < light)
        {
            response = (byte)(response | 0x02);
            if (plate.Group.Threshold.LightMin > light)
            {
                breached |= Thresholds.MinLight;
            }
            else
            {
                breached |= Thresholds.MaxLight;
            }
        }

        if (plate.Group.Threshold.TemperatureMin > temperature ||
            plate.Group.Threshold.TemperatureMax < temperature)
        {
            response = (byte)(response | 0x04);
            if (plate.Group.Threshold.TemperatureMin > temperature)
            {
                breached |= Thresholds.MinTemperature;
            }
            else
            {
                breached |= Thresholds.MaxTemperature;
            }
        }

        if (plate.Group.Threshold.HumidityMin > humidity || plate.Group.Threshold.HumidityMax < humidity)
        {
            response = (byte)(response | 0x08);
            if (plate.Group.Threshold.HumidityMin > humidity)
            {
                breached |= Thresholds.MinHumidity;
            }
            else
            {
                breached |= Thresholds.MaxHumidity;
            }
        }

        if (plate.Group.Threshold.BatteryPercentageMin > battery ||
            plate.Group.Threshold.BatteryPercentageMax < battery)
        {
            response = (byte)(response | 0x10);
            if (plate.Group.Threshold.BatteryPercentageMin > battery)
            {
                breached |= Thresholds.MinBatteryPercentage;
            }
            else
            {
                breached |= Thresholds.MaxBatteryPercentage;
            }
        }

        if (plate.Group.Threshold.GForceMin > gForce || plate.Group.Threshold.GForceMax < gForce)
        {
            response = (byte)(response | 0x20);
            if (plate.Group.Threshold.GForceMin > gForce)
            {
                breached |= Thresholds.MinGForce;
            }
            else
            {
                breached |= Thresholds.MaxGForce;
            }
        }

        return breached;
    }
}