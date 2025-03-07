using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Repositories;

public interface IPlateAlarmsRepository
{
    Task<Plate?> GetPlateAlarms(int plateId);
    Task<PlateGroup?> GetPlateGroupAlarms(int plateGroupId);
    Task<List<PlateGroup>> GetAllAlarms();
    Task<bool> AcknowledgeAlarm(int alarmId, bool acknowledged);  
}