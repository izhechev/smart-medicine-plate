using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Application.Mappers;

public static class PlateAlarmMapper
{
    public static PlateAlarmDto MapToDto(this PlateAlarm plateAlarm) => new()
    {
        Id = plateAlarm.Id,
        Time = plateAlarm.Time,
        Value = plateAlarm.Value,
        Threshold = plateAlarm.Threshold,
        BreachedThreshold = (ThresholdsDto) plateAlarm.BreachedThreshold,
        Acknowledged = plateAlarm.Acknowledged
    };

    public static PlateAlarm MapToDomain(this PlateAlarmDto plateAlarmDto) => new()
    {
        Id = plateAlarmDto.Id,
        Time = plateAlarmDto.Time,
        Value = plateAlarmDto.Value,
        Threshold = plateAlarmDto.Threshold,
        BreachedThreshold = (Thresholds) plateAlarmDto.BreachedThreshold,
        Acknowledged = plateAlarmDto.Acknowledged
    };
}