using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Application.Mappers;

public static class PlateGroupMapper
{
    public static PlateGroupDto MapToDto(this PlateGroup plateGroup, int plateId = 0) => new PlateGroupDto
    {
        Id = plateGroup.Id,
        Name = plateGroup.Name,
        Description = plateGroup.Description,
        Plates = plateGroup.Plates?.Where(p => p.Id != plateId).Select(plate => plate.MapToDto()).ToList() ?? [],
        Threshold = plateGroup.Threshold?.MapToDtoWithoutGroup()
    };

    public static PlateGroup MapToDomain(this PlateGroupDto plateGroupDto) => new PlateGroup
    {
        Id = plateGroupDto.Id,
        Name = plateGroupDto.Name,
        Description = plateGroupDto.Description,
        Plates = plateGroupDto.Plates?.Select(plate => plate.MapToDomain()).ToList() ?? [],
        Threshold = plateGroupDto.Threshold?.MapToDomainWithoutGroup() ?? null!
    };
    
    public static PlateGroupDto MapToDtoWithoutPlates(this PlateGroup plateGroup) => new PlateGroupDto
    {
        Id = plateGroup.Id,
        Name = plateGroup.Name,
        Description = plateGroup.Description,
        Threshold = plateGroup.Threshold?.MapToDtoWithoutGroup()
    };
    
    public static PlateGroup MapToDomainWithoutPlates(this PlateGroupDto plateGroupDto) => new PlateGroup
    {
        Id = plateGroupDto.Id,
        Name = plateGroupDto.Name,
        Description = plateGroupDto.Description,
        Threshold = plateGroupDto.Threshold?.MapToDomainWithoutGroup() ?? null!
    };
}