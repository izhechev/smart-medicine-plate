using SmartMedicine.Application.Dtos;

namespace SmartMedicine.API.Models.Response.PlateData;

public class PlateDataResponse
{
    public long Time { get; set; }
    public double BatteryPercentage { get; set; }
    public double Light { get; set; }
    public double GForce { get; set; }
    public double Temperature { get; set; }
    public double Humidity { get; set; }
    public string[] BreachedThresholds { get; set; } = [];
}