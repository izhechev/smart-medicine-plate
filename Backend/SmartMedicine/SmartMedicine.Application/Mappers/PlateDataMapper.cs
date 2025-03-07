using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Application.Mappers;

public static class PlateDataMapper
{
    public static PlateDataDto MapToDto(this PlateData plateData) => new PlateDataDto
    {
        Id = plateData.Id,
        Time = plateData.Time,
        BatteryPercentage = plateData.BatteryPercentage,
        Light = plateData.Light,
        GForce = plateData.GForce,
        Temperature = plateData.Temperature,
        Humidity = plateData.Humidity,
        BreachedThresholds = (ThresholdsDto) plateData.BreachedThresholds,
    };

    public static PlateData MapToDomain(this PlateDataDto plateDataDto) => new PlateData
    {
        Id = plateDataDto.Id,
        Time = plateDataDto.Time,
        BatteryPercentage = plateDataDto.BatteryPercentage,
        Light = plateDataDto.Light,
        GForce = plateDataDto.GForce,
        Temperature = plateDataDto.Temperature,
        Humidity = plateDataDto.Humidity,
        BreachedThresholds = (Thresholds) plateDataDto.BreachedThresholds!
    };
}