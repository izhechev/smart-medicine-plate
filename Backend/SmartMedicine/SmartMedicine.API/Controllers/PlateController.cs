using System.Diagnostics;
using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using SmartMedicine.API.Models.Request.Plate;
using SmartMedicine.API.Models.Response.Plate;
using SmartMedicine.API.Models.Response.PlateAlarm;
using SmartMedicine.API.Models.Response.PlateData;
using SmartMedicine.API.Models.Response.PlateGroup;
using SmartMedicine.API.Models.Response.PlateGroupThreshold;
using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Services;
using SmartMedicine.Domain.Exceptions;
using SmartMedicine.Domain.Handlers;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api/[controller]")]
public class PlateController(ILogger<BaseController> logger, PlateService plateService, PlateGroupService plateGroupService) : BaseController(logger)
{
    [HttpGet]
    [ProducesResponseType<List<SimplePlateResponse>>(StatusCodes.Status200OK)]
    public async Task<Ok<IEnumerable<SimplePlateResponse>>> GetPlatesAsync()
    {
        return TypedResults.Ok((await plateService.GetPlatesAsync())
            .Select(plate => new SimplePlateResponse
            {
                Id = plate.Id,
                IMEI = plate.IMEI,
                Name = plate.Name,
                Description = plate.Description,
                Identify = plate.Identify
            }));
    }
    
    [HttpGet("{id:int}")]
    [ProducesResponseType<SimplePlateResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<PlateWithPlateGroupAndDataAndAlarmsResponse>, NotFound>> GetPlateAsync(int id, bool group = false, bool latestData = false, bool alarms = false)
    {
        PlateDto? plate = await plateService.GetPlateAsync(id, group, latestData, alarms);
        
        if (plate is null) return TypedResults.NotFound();

        Ok<PlateWithPlateGroupAndDataAndAlarmsResponse> result = TypedResults.Ok(new PlateWithPlateGroupAndDataAndAlarmsResponse
        {
            Id = plate.Id,
            IMEI = plate.IMEI,
            Name = plate.Name,
            Description = plate.Description,
            Identify = plate.Identify
        });
        
        if (group)
        {
            result.Value!.Group = new PlateGroupResponse
            {
                Id = plate.Group!.Id,
                Name = plate.Group.Name,
                Description = plate.Group.Description,
                Plates = plate.Group.Plates.Select(groupPlate => new SimplePlateResponse
                {
                    Id = groupPlate.Id,
                    IMEI = groupPlate.IMEI,
                    Name = groupPlate.Name,
                    Description = groupPlate.Description,
                    Identify = groupPlate.Identify
                }).ToList()
            };
            
            if (plate.Group.Threshold is not null)
            {
                result.Value!.Group.Threshold = new PlateGroupThresholdResponse
                {
                    BatteryPercentageMin = plate.Group.Threshold.BatteryPercentageMin,
                    BatteryPercentageMax = plate.Group.Threshold.BatteryPercentageMax,
                    LightMin = plate.Group.Threshold.LightMin,
                    LightMax = plate.Group.Threshold.LightMax,
                    GForceMin = plate.Group.Threshold.GForceMin,
                    GForceMax = plate.Group.Threshold.GForceMax,
                    TemperatureMin = plate.Group.Threshold.TemperatureMin,
                    TemperatureMax = plate.Group.Threshold.TemperatureMax,
                    HumidityMin = plate.Group.Threshold.HumidityMin,
                    HumidityMax = plate.Group.Threshold.HumidityMax
                };
            }
        }

        if (latestData)
        {
            result.Value!.Data = plate.Data.Select(data => new PlateDataResponse
            {
                Time = data.Time,
                BatteryPercentage = data.BatteryPercentage,
                Light = data.Light,
                GForce = data.GForce,
                Temperature = data.Temperature,
                Humidity = data.Humidity,
                // BreachedThresholds is a flag enum, so we need to convert it to a string array
                BreachedThresholds = data.BreachedThresholds == 0 ? [] : data.BreachedThresholds.ToString()?.Split(", ").ToArray() ?? [],
                
            }).ToList();
        }
        
        if (alarms)
        {
            result.Value!.Alarms = plate.Alarms.Select(alarm => new AlarmResponse
            {
                Id = alarm.Id,
                Time = alarm.Time,
                Value = alarm.Value,
                Threshold = alarm.Threshold,
                BreachedThreshold = alarm.BreachedThreshold,
                Acknowledged = alarm.Acknowledged
            }).ToList();
        }

        return result;
    }
    
    [HttpPost]
    [ProducesResponseType<SimplePlateResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<SimplePlateResponse>, ValidationProblem>> CreatePlateAsync(PlateCreateRequest plate)
    {
        Dictionary<string, string[]> errors = new();
        
        plate.IMEI = plate.IMEI.Trim();
        plate.Name = plate.Name.Trim();
        plate.Description = plate.Description.Trim();

        PlateGroupDto? group = null;
        
        if (plate.GroupId <= 0)
        {
            errors.Add(nameof(PlateCreateRequest.GroupId), ["Group is required"]);
        }
        else
        {
            group = await plateGroupService.GetPlateGroupAsync(plate.GroupId);

            if (group is null)
            {
                errors.Add(nameof(PlateCreateRequest.GroupId), ["Group not found"]);
            }
        }

        if (string.IsNullOrWhiteSpace(plate.IMEI))
        {
            errors.Add(nameof(PlateCreateRequest.IMEI), ["IMEI is required"]);
        }
        else
        {
            if (!IMEIHandler.IsValidIMEISerialNumber(plate.IMEI))
            {
                errors.Add(nameof(PlateCreateRequest.IMEI), ["Invalid IMEI Serial Number (6 digits)"]);
            }
        }
        
        if (string.IsNullOrWhiteSpace(plate.Name))
        {
            errors.Add(nameof(PlateCreateRequest.Name), ["Name is required"]);
        }
        
        if (string.IsNullOrWhiteSpace(plate.Description))
        {
            errors.Add(nameof(PlateCreateRequest.Description), ["Description is required"]);
        }
        
        if (errors.Count > 0)
        {
            return TypedResults.ValidationProblem(errors);
        }
        
        PlateDto plateDto = new()
        {
            IMEI = plate.IMEI,
            Name = plate.Name,
            Description = plate.Description,
            Identify = false,
            Group = group
        };

        try
        {
            PlateDto createdPlate = await plateService.CreatePlateAsync(plateDto);
            return TypedResults.Ok(new SimplePlateResponse
            {
                Id = createdPlate.Id,
                IMEI = createdPlate.IMEI,
                Name = createdPlate.Name,
                Description = createdPlate.Description,
                Identify = createdPlate.Identify
            });
        }
        catch (DuplicateIMEIException exception)
        {
            errors.Add(nameof(PlateCreateRequest.IMEI), [exception.Message]);
        }

        return TypedResults.ValidationProblem(errors);
    }
    
    [HttpPut("{id:int}")]
    [ProducesResponseType<SimplePlateResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<SimplePlateResponse>, ValidationProblem>> UpdatePlateAsync(int id, PlateUpdateRequest plate)
    {
        Dictionary<string, string[]> errors = new();
        
        PlateGroupDto? group = await plateGroupService.GetPlateGroupByPlateAsync(id);

        if (group is null)
        {
            errors.Add(nameof(PlateUpdateRequest.GroupId), ["Group not found"]);
        }
        
        PlateDto? plateDto = await plateService.GetPlateAsync(id);

        if (plateDto is null)
        {
            errors.Add(nameof(id), ["Plate not found"]);
        }
        
        if (errors.Count > 0)
        {
            return TypedResults.ValidationProblem(errors);
        }

        // plateDto cannot be null here
        Debug.Assert(plateDto != null, nameof(plateDto) + " != null");
        
        plateDto.Group = group;
        
        if (plate.GroupId is not null && plate.GroupId != plateDto.Group?.Id && plate.GroupId > 0)
        {
            PlateGroupDto? newGroup = await plateGroupService.GetPlateGroupAsync((int) plate.GroupId);

            if (newGroup is null)
            {
                errors.Add(nameof(PlateUpdateRequest.GroupId), ["New group not found"]);
            }
            
            plateDto.Group = newGroup;
        }

        if (plate.IMEI is not null && !string.IsNullOrWhiteSpace(plate.IMEI.Trim()))
        {
            plate.IMEI = plate.IMEI.Trim();
            if (!IMEIHandler.IsValidIMEISerialNumber(plate.IMEI))
            {
                errors.Add(nameof(PlateUpdateRequest.IMEI), ["Invalid IMEI Serial Number (6 digits)"]);
            }
            
            plateDto.IMEI = plate.IMEI;
        }
        
        if (plate.Name is not null && !string.IsNullOrWhiteSpace(plate.Name.Trim()))
        {
            plateDto.Name = plate.Name.Trim();
        }
        
        if (plate.Description is not null && !string.IsNullOrWhiteSpace(plate.Description.Trim()))
        {
            plateDto.Description = plate.Description.Trim();
        }
        
        if (plate.Identify is not null)
        {
            plateDto.Identify = plate.Identify.Value;
        }
        
        if (errors.Count > 0)
        {
            return TypedResults.ValidationProblem(errors);
        }
        
        try
        {
            PlateDto updatedPlate = await plateService.UpdatePlateAsync(plateDto);
            return TypedResults.Ok(new SimplePlateResponse
            {
                Id = updatedPlate.Id,
                IMEI = updatedPlate.IMEI,
                Name = updatedPlate.Name,
                Description = updatedPlate.Description,
                Identify = updatedPlate.Identify
            });
        }
        catch (DuplicateIMEIException exception)
        {
            errors.Add(nameof(PlateCreateRequest.IMEI), [exception.Message]);
        }

        return TypedResults.ValidationProblem(errors);
    }


    [HttpDelete("{id:int}")]
    [ProducesResponseType<SimplePlateResponse>(StatusCodes.Status200OK)]
    public async Task<Results<Ok, ValidationProblem>> DeletePlateAsync(int id)
    {
        await plateService.DeletePlateAsync(id);

        return TypedResults.Ok();
    }
}