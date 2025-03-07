using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Mappers;
using SmartMedicine.Domain.Repositories;

namespace SmartMedicine.Application.Services;

public class PlateAlarmsService(IPlateAlarmsRepository plateAlarmsRepository)
{
    public async Task<PlateDto?> GetPlateAlarms(int plateId)
    {
        return (await plateAlarmsRepository.GetPlateAlarms(plateId))?.MapToDto();
    }
    
    public async Task<PlateGroupDto?> GetPlateGroupAlarms(int plateGroupId)
    {
        return (await plateAlarmsRepository.GetPlateGroupAlarms(plateGroupId))?.MapToDto();
    }
    
    public async Task<List<PlateGroupDto>> GetAllAlarms()
    {
        return (await plateAlarmsRepository.GetAllAlarms()).Select(pg => pg.MapToDto()).ToList();
    }
    
    public Task<bool> AcknowledgeAlarm(int alarmId, bool acknowledged)
    {
        return plateAlarmsRepository.AcknowledgeAlarm(alarmId, acknowledged);
    }
}