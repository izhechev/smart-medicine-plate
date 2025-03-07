using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Mappers;
using SmartMedicine.Domain.Repositories;

namespace SmartMedicine.Application.Services;

public class PlateGroupService(IPlateGroupRepository plateGroupRepository)
{
    public async Task<PlateGroupDto?> GetPlateGroupAsync(int id, bool thresholds = false, bool plates = false, bool alarms = false)
    {
        return (await plateGroupRepository.GetPlateGroupAsync(id, thresholds, plates, alarms))?.MapToDto();
    }
    
    public async Task<PlateGroupDto?> GetPlateGroupByPlateAsync(int id) 
    {
        return (await plateGroupRepository.GetPlateGroupByPlateAsync(id))?.MapToDto();
    }

    public async Task<List<PlateGroupDto>> GetPlateGroupsAsync()
    {
        return (await plateGroupRepository.GetPlateGroupsAsync())
            .Select(plateGroup => plateGroup.MapToDto())
            .ToList();
    }

    public async Task<PlateGroupDto> CreatePlateGroupAsync(PlateGroupDto plateGroup)
    {
        return (await plateGroupRepository.CreatePlateGroupAsync(plateGroup.MapToDomain())).MapToDto();
    }

    public async Task<PlateGroupDto> UpdatePlateGroupAsync(PlateGroupDto plateGroup)
    {
        return (await plateGroupRepository.UpdatePlateGroupAsync(plateGroup.MapToDomain())).MapToDto();
    }

    public Task DeletePlateGroupAsync(int id)
    { 
        return plateGroupRepository.DeletePlateGroupAsync(id);
    }
    
    public Task MovePlatesToGroupAsync(int groupId, List<int> plateIds)
    {
        return plateGroupRepository.MovePlatesToGroupAsync(groupId, plateIds);
    }
}