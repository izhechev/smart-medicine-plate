using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Mappers;
using SmartMedicine.Domain.Repositories;

namespace SmartMedicine.Application.Services;

public class PlateGroupThresholdService(IPlateGroupThresholdRepository plateGroupThresholdRepository)
{
    public async Task<PlateGroupThresholdDto?> GetPlateGroupThresholdAsync(int id)
    {
        return (await plateGroupThresholdRepository.GetPlateGroupThresholdAsync(id))?.MapToDtoWithoutGroup();
    }
    
    public async Task<PlateGroupThresholdDto?> GetPlateGroupThresholdByPlateGroupAsync(int plateGroupId)
    {
        return (await plateGroupThresholdRepository.GetPlateGroupThresholdByPlateGroupAsync(plateGroupId))?.MapToDtoWithoutGroup();
    }
    
    public async Task<List<PlateGroupThresholdDto>> GetPlateGroupThresholdsAsync()
    {
        return (await plateGroupThresholdRepository.GetPlateGroupThresholdsAsync()).Select(t => t.MapToDtoWithoutGroup()).ToList();
    }
    
    public async Task<PlateGroupThresholdDto?> UpdatePlateGroupThresholdAsync(int groupId, PlateGroupThresholdDto plateGroupThresholdDto)
    {
        return (await plateGroupThresholdRepository.UpdatePlateGroupThresholdAsync(groupId, plateGroupThresholdDto.MapToDomain())).MapToDto();
    }
    
}