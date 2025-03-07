using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Repositories;

public interface IPlateGroupThresholdRepository
{
    Task<PlateGroupThreshold?> GetPlateGroupThresholdAsync(int id);
    Task<PlateGroupThreshold?> GetPlateGroupThresholdByPlateGroupAsync(int plateGroupId);
    Task<List<PlateGroupThreshold>> GetPlateGroupThresholdsAsync();
    Task<PlateGroupThreshold> UpdatePlateGroupThresholdAsync(int groupId, PlateGroupThreshold plateGroupThreshold);
}