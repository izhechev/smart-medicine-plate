using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Mappers;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;

namespace SmartMedicine.Application.Services;

public class PlateService(IPlateRepository plateRepository)
{
    public async Task<PlateDto?> GetPlateAsync(int id, bool group = false, bool latestData = false, bool alarms = false)
    {
        Plate? plate = await plateRepository.GetPlateAsync(id, group, latestData, alarms);
        return plate?.MapToDtoWithPlates(id);
    }
    
    public async Task<PlateDto?> GetPlateWithPlateGroupAsync(int id)
    {
        Plate? plate = await plateRepository.GetPlateWithPlateGroupAsync(id);
        return plate?.MapToDto();
    }

    public async Task<List<PlateDto>> GetPlatesAsync()
    {
        return (await plateRepository.GetPlatesAsync())
            .Select(plate => plate.MapToDto())
            .ToList();
    }

    public async Task<List<PlateDto>> GetPlatesByGroupAsync(int groupId)
    {
        return (await plateRepository.GetPlatesByGroupAsync(groupId))
            .Select(plate => plate.MapToDto())
            .ToList();
    }

    public async Task<PlateDto> CreatePlateAsync(PlateDto plate)
    {
        return (await plateRepository.CreatePlateAsync(plate.MapToDomain())).MapToDto();
    }

    public async Task<PlateDto> UpdatePlateAsync(PlateDto plate)
    {
        return (await plateRepository.UpdatePlateAsync(plate.MapToDomain())).MapToDto();
    }

    public Task DeletePlateAsync(int id)
    { 
        return plateRepository.DeletePlateAsync(id);
    }
}