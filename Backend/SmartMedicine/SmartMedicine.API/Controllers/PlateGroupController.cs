using System.Diagnostics;
using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using Microsoft.Extensions.Options;
using SmartMedicine.API.Models.Request.PlateGroup;
using SmartMedicine.API.Models.Response.Plate;
using SmartMedicine.API.Models.Response.PlateAlarm;
using SmartMedicine.API.Models.Response.PlateGroup;
using SmartMedicine.API.Models.Response.PlateGroupThreshold;
using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Services;
using SmartMedicine.Infrastructure.Options;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api/[controller]")]
public class PlateGroupController(ILogger<BaseController> logger, PlateGroupService plateGroupService, IOptions<ThresholdSettings> thresholdSettings) : BaseController(logger)
{
    [HttpGet]
    [ProducesResponseType<List<SimplePlateGroupResponse>>(StatusCodes.Status200OK)]
    public async Task<Ok<IEnumerable<SimplePlateGroupResponse>>> GetPlateGroupsAsync()
    {
        return TypedResults.Ok((await plateGroupService.GetPlateGroupsAsync())
            .Select(plateGroup => new SimplePlateGroupResponse
            {
                Id = plateGroup.Id,
                Name = plateGroup.Name,
                Description = plateGroup.Description
            }));
    }
    
    [HttpGet("{id}")]
    [ProducesResponseType<PlateGroupResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<PlateGroupResponseWithAlarms>, NotFound>> GetPlateGroupAsync(int id, bool thresholds = false, bool plates = false, bool alarms = false)
    {
        PlateGroupDto? plateGroup = await plateGroupService.GetPlateGroupAsync(id, thresholds, plates, alarms);
        
        if (plateGroup is null) return TypedResults.NotFound();


        PlateGroupResponseWithAlarms response = new()
        {
            Id = plateGroup.Id,
            Name = plateGroup.Name,
            Description = plateGroup.Description,
            Plates = plateGroup.Plates.Select(plate => new PlateAlarmsResponse
            {
                Id = plate.Id,
                Name = plate.Name,
                Description = plate.Description,
                IMEI = plate.IMEI,
                Alarms = plate.Alarms.Select(alarm => new AlarmResponse
                {
                    Id = alarm.Id,
                    Time = alarm.Time,
                    Value = alarm.Value,
                    Threshold = alarm.Threshold,
                    BreachedThreshold = alarm.BreachedThreshold,
                    Acknowledged = alarm.Acknowledged
                }).ToList()
            }).ToList(),
        };
        
        if (thresholds && plateGroup.Threshold is not null)
        {
            response.Threshold = new PlateGroupThresholdResponse
            {
                BatteryPercentageMin = plateGroup.Threshold.BatteryPercentageMin,
                BatteryPercentageMax = plateGroup.Threshold.BatteryPercentageMax,
                LightMin = plateGroup.Threshold.LightMin,
                LightMax = plateGroup.Threshold.LightMax,
                GForceMin = plateGroup.Threshold.GForceMin,
                GForceMax = plateGroup.Threshold.GForceMax,
                TemperatureMin = plateGroup.Threshold.TemperatureMin,
                TemperatureMax = plateGroup.Threshold.TemperatureMax,
                HumidityMin = plateGroup.Threshold.HumidityMin,
                HumidityMax = plateGroup.Threshold.HumidityMax
            };
        }
        
        return TypedResults.Ok(response);
    }
    
    [HttpPost]
    [ProducesResponseType<SimplePlateGroupResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<SimplePlateGroupResponse>, ValidationProblem>> CreatePlateGroupAsync(PlateGroupCreateRequest plateGroup)
    {
        Dictionary<string, string[]> errors = new();
        
        plateGroup.Name = plateGroup.Name.Trim();
        plateGroup.Description = plateGroup.Description.Trim();
        
        if (string.IsNullOrWhiteSpace(plateGroup.Name))
        {
            errors.Add("Name", ["Name is required"]);
        }
        
        if (string.IsNullOrWhiteSpace(plateGroup.Description))
        {
            errors.Add("Description", ["Description is required"]);
        }
        
        if (errors.Count > 0)
        {
            return TypedResults.ValidationProblem(errors);
        }

        PlateGroupThresholdDto thresholdDto = new()
        {
            // Using the threshold settings from the appsettings.json file or environment variables
            BatteryPercentageMin = thresholdSettings.Value.BatteryPercentageMin,
            BatteryPercentageMax = thresholdSettings.Value.BatteryPercentageMax,
            LightMin = thresholdSettings.Value.LightMin,
            LightMax = thresholdSettings.Value.LightMax,
            GForceMin = thresholdSettings.Value.GForceMin,
            GForceMax = thresholdSettings.Value.GForceMax,
            TemperatureMin = thresholdSettings.Value.TemperatureMin,
            TemperatureMax = thresholdSettings.Value.TemperatureMax,
            HumidityMin = thresholdSettings.Value.HumidityMin,
            HumidityMax = thresholdSettings.Value.HumidityMax
        };

        PlateGroupDto plateGroupDto = new()
        {
            Name = plateGroup.Name,
            Description = plateGroup.Description,
            Threshold = thresholdDto
        };
        
        thresholdDto.Group = plateGroupDto;

        PlateGroupDto createdPlateGroup = await plateGroupService.CreatePlateGroupAsync(plateGroupDto);


        return TypedResults.Ok(new SimplePlateGroupResponse
        {
            Id = createdPlateGroup.Id,
            Name = createdPlateGroup.Name,
            Description = createdPlateGroup.Description
        });
    }
    
    [HttpPut("{id}")]
    [ProducesResponseType<SimplePlateGroupResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<SimplePlateGroupResponse>, ValidationProblem>> UpdatePlateGroupAsync(int id, PlateGroupUpdateRequest plateGroup)
    {
        Dictionary<string, string[]> errors = new();
        
        PlateGroupDto? plateGroupDto = await plateGroupService.GetPlateGroupAsync(id);
        
        if (plateGroupDto is null)
        {
            errors.Add(nameof(id), ["Plate group not found"]);
        }
        
        if (errors.Count > 0)
        {
            return TypedResults.ValidationProblem(errors);
        }
        
        //plateGroupDto cannot be null here
        Debug.Assert(plateGroupDto is not null, nameof(plateGroupDto) + " is not null");
        
        if (plateGroup.Name is not null && !string.IsNullOrWhiteSpace(plateGroup.Name.Trim()))
        {
            plateGroupDto.Name = plateGroup.Name.Trim();
        }
        
        if (plateGroup.Description is not null && !string.IsNullOrWhiteSpace(plateGroup.Description.Trim()))
        {
            plateGroupDto.Description = plateGroup.Description.Trim();
        }

        PlateGroupDto updatedPlateGroup = await plateGroupService.UpdatePlateGroupAsync(plateGroupDto);

        return TypedResults.Ok(new SimplePlateGroupResponse
        {
            Id = updatedPlateGroup.Id,
            Name = updatedPlateGroup.Name,
            Description = updatedPlateGroup.Description
        });
    }
    
    [HttpDelete("{id}")]
    [ProducesResponseType(StatusCodes.Status204NoContent)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<NoContent, NotFound, BadRequest<string>>> DeletePlateGroupAsync(int id)
    {
        if (id is 1)
        {
            return TypedResults.BadRequest("Cannot delete the default plate group");
        }
        
        PlateGroupDto? plateGroup = await plateGroupService.GetPlateGroupAsync(id, plates: true);
        
        if (plateGroup is null)
        {
            return TypedResults.NotFound();
        }

        List<PlateDto> plates = plateGroup.Plates;
            
        if (plates.Count > 0)
        {
            await plateGroupService.MovePlatesToGroupAsync(1, plates.Select(plate => plate.Id).ToList());
        }

        await plateGroupService.DeletePlateGroupAsync(id);
        
        return TypedResults.NoContent();
    }
}