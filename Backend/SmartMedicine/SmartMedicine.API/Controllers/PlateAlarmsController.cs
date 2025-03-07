using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using SmartMedicine.API.Models.Request.PlateAlarm;
using SmartMedicine.API.Models.Response.PlateAlarm;
using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Services;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api")]
public class PlateAlarmsController(ILogger<BaseController> logger, PlateAlarmsService plateAlarmsService) : BaseController(logger)
{

    [HttpGet("Plate/{plateId:int}/Alarms")]
    [ProducesResponseType(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<PlateAlarmsResponse>, NotFound>> GetPlateAlarms(int plateId)
    {
        PlateDto? plate = await plateAlarmsService.GetPlateAlarms(plateId);
        if (plate == null)
        {
            return TypedResults.NotFound();
        }

        return TypedResults.Ok(new PlateAlarmsResponse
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
        });
    }
    
    [HttpGet("PlateGroup/{plateGroupId:int}/Alarms")]
    [ProducesResponseType(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<PlateGroupAlarmsResponse>, NotFound>> GetPlateGroupAlarms(int plateGroupId)
    {
        PlateGroupDto? plateGroup = await plateAlarmsService.GetPlateGroupAlarms(plateGroupId);
        if (plateGroup == null)
        {
            return TypedResults.NotFound();
        }

        return TypedResults.Ok(new PlateGroupAlarmsResponse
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
            }).ToList()
        });
    }
    
    [HttpGet("/Alarms")]
    [ProducesResponseType(StatusCodes.Status200OK)]
    public async Task<Ok<List<PlateGroupAlarmsResponse>>> GetAlarms()
    {
        List<PlateGroupDto> groups = await plateAlarmsService.GetAllAlarms();
        return TypedResults.Ok(groups.Select(group => new PlateGroupAlarmsResponse
        {
            Id = group.Id,
            Name = group.Name,
            Description = group.Description,
            Plates = group.Plates.Select(plate => new PlateAlarmsResponse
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
            }).ToList()
        }).ToList());
    }
    
    [HttpPut("Alarms/{alarmId:int}/Acknowledge")]
    [ProducesResponseType(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok, NotFound>> AcknowledgeAlarm(int alarmId, AcknowledgeAlarmRequest request)
    {
        bool success = await plateAlarmsService.AcknowledgeAlarm(alarmId, request.Acknowledged);
        return success ? TypedResults.Ok() : TypedResults.NotFound();
    }
}