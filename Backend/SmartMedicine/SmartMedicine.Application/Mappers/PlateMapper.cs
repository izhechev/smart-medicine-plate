using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Application.Mappers;

public static class PlateMapper
{
    public static PlateDto MapToDto(this Plate plate) => new PlateDto
    {
        Id = plate.Id,
        IMEI = plate.IMEI,
        Name = plate.Name,
        Description = plate.Description,
        Identify = plate.Identify,
        Group = plate.Group?.MapToDtoWithoutPlates(),
        Data = plate.Data?.Select(data => data.MapToDto()).ToList() ?? [],
        Alarms = plate.Alarms?.Select(alarm => alarm.MapToDto()).ToList() ?? []
    };
    
    public static PlateDto MapToDtoWithPlates(this Plate plate, int plateId) => new PlateDto
    {
        Id = plate.Id,
        IMEI = plate.IMEI,
        Name = plate.Name,
        Description = plate.Description,
        Identify = plate.Identify,
        Group = plate.Group?.MapToDto(plateId),
        Data = plate.Data?.Select(data => data.MapToDto()).ToList() ?? [],
        Alarms = plate.Alarms?.Select(alarm => alarm.MapToDto()).ToList() ?? []
    };

    public static Plate MapToDomain(this PlateDto plateDto) => new Plate
    {
        Id = plateDto.Id,
        PlateGroupId = plateDto.Group?.Id ?? 0,
        IMEI = plateDto.IMEI,
        Name = plateDto.Name,
        Description = plateDto.Description,
        Identify = plateDto.Identify,
        Group = plateDto.Group?.MapToDomainWithoutPlates() ?? null!,
        Data = plateDto.Data?.Select(data => data.MapToDomain()).ToList() ?? [],
        Alarms = plateDto.Alarms?.Select(alarm => alarm.MapToDomain()).ToList() ?? []
    };
}