using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Application.Mappers;

public static class PlateGroupThresholdMapper
{
    public static PlateGroupThresholdDto MapToDto(this PlateGroupThreshold plateGroupThreshold) => new()
    {
        Id = plateGroupThreshold.Id,
        BatteryPercentageMin = plateGroupThreshold.BatteryPercentageMin,
        BatteryPercentageMax = plateGroupThreshold.BatteryPercentageMax,
        LightMin = plateGroupThreshold.LightMin,
        LightMax = plateGroupThreshold.LightMax,
        GForceMin = plateGroupThreshold.GForceMin,
        GForceMax = plateGroupThreshold.GForceMax,
        TemperatureMin = plateGroupThreshold.TemperatureMin,
        TemperatureMax = plateGroupThreshold.TemperatureMax,
        HumidityMin = plateGroupThreshold.HumidityMin,
        HumidityMax = plateGroupThreshold.HumidityMax,
        Group = plateGroupThreshold.Group.MapToDto()
    };

    public static PlateGroupThreshold MapToDomain(this PlateGroupThresholdDto plateGroupThresholdDto) => new()
    {
        Id = plateGroupThresholdDto.Id,
        BatteryPercentageMin = plateGroupThresholdDto.BatteryPercentageMin,
        BatteryPercentageMax = plateGroupThresholdDto.BatteryPercentageMax,
        LightMin = plateGroupThresholdDto.LightMin,
        LightMax = plateGroupThresholdDto.LightMax,
        GForceMin = plateGroupThresholdDto.GForceMin,
        GForceMax = plateGroupThresholdDto.GForceMax,
        TemperatureMin = plateGroupThresholdDto.TemperatureMin,
        TemperatureMax = plateGroupThresholdDto.TemperatureMax,
        HumidityMin = plateGroupThresholdDto.HumidityMin,
        HumidityMax = plateGroupThresholdDto.HumidityMax,
        Group = plateGroupThresholdDto.Group?.MapToDomain() ?? null!
    };
    
    public static PlateGroupThresholdDto MapToDtoWithoutGroup(this PlateGroupThreshold plateGroupThreshold) => new()
    {
        Id = plateGroupThreshold.Id,
        BatteryPercentageMin = plateGroupThreshold.BatteryPercentageMin,
        BatteryPercentageMax = plateGroupThreshold.BatteryPercentageMax,
        LightMin = plateGroupThreshold.LightMin,
        LightMax = plateGroupThreshold.LightMax,
        GForceMin = plateGroupThreshold.GForceMin,
        GForceMax = plateGroupThreshold.GForceMax,
        TemperatureMin = plateGroupThreshold.TemperatureMin,
        TemperatureMax = plateGroupThreshold.TemperatureMax,
        HumidityMin = plateGroupThreshold.HumidityMin,
        HumidityMax = plateGroupThreshold.HumidityMax
    };

    public static PlateGroupThreshold MapToDomainWithoutGroup(this PlateGroupThresholdDto plateGroupThresholdDto) => new()
    {
        Id = plateGroupThresholdDto.Id,
        PlateGroupId = plateGroupThresholdDto.Group?.Id ?? 0,
        BatteryPercentageMin = plateGroupThresholdDto.BatteryPercentageMin,
        BatteryPercentageMax = plateGroupThresholdDto.BatteryPercentageMax,
        LightMin = plateGroupThresholdDto.LightMin,
        LightMax = plateGroupThresholdDto.LightMax,
        GForceMin = plateGroupThresholdDto.GForceMin,
        GForceMax = plateGroupThresholdDto.GForceMax,
        TemperatureMin = plateGroupThresholdDto.TemperatureMin,
        TemperatureMax = plateGroupThresholdDto.TemperatureMax,
        HumidityMin = plateGroupThresholdDto.HumidityMin,
        HumidityMax = plateGroupThresholdDto.HumidityMax
    };
}