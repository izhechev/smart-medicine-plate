using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Repositories;

public interface IPlateRepository
{
    Task<Plate?> GetPlateAsync(int id, bool group = false, bool latestData = false, bool alarms = false);
    Task<Plate?> GetPlateWithPlateGroupAsync(int id);
    Task<List<Plate>> GetPlatesAsync();
    Task<List<Plate>> GetPlatesByGroupAsync(int groupId);
    Task<Plate> CreatePlateAsync(Plate plate);
    Task<Plate> UpdatePlateAsync(Plate plate);
    Task DeletePlateAsync(int id);
}