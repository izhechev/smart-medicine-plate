using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Repositories;

public interface IPlateGroupRepository
{
    Task<PlateGroup?> GetPlateGroupAsync(int id, bool thresholds = false, bool plates = false, bool alarms = false);
    Task<PlateGroup?> GetPlateGroupByPlateAsync(int id);
    Task<List<PlateGroup>> GetPlateGroupsAsync();
    Task<PlateGroup> CreatePlateGroupAsync(PlateGroup plateGroup);
    Task<PlateGroup> UpdatePlateGroupAsync(PlateGroup plateGroup);
    Task DeletePlateGroupAsync(int id);
    
    Task MovePlatesToGroupAsync(int groupId, List<int> plateIds);
}