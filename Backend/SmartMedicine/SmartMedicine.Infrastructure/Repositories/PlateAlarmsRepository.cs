using Microsoft.EntityFrameworkCore;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Database;

namespace SmartMedicine.Infrastructure.Repositories;

public class PlateAlarmsRepository(SmartMedicineDbContext dbContext) : IPlateAlarmsRepository
{
    public Task<Plate?> GetPlateAlarms(int plateId)
    {
        return dbContext.Plates
            .Include(p => p.Alarms)
            .FirstOrDefaultAsync(p => p.Id == plateId);
    }

    public Task<PlateGroup?> GetPlateGroupAlarms(int plateGroupId)
    {
        return dbContext.PlateGroups
            .Include(pg => pg.Plates)
            .ThenInclude(p => p.Alarms)
            .FirstOrDefaultAsync(pg => pg.Id == plateGroupId);
    }
    
    public Task<List<PlateGroup>> GetAllAlarms()
    {
        return dbContext.PlateGroups
            .Include(pg => pg.Plates)
            .ThenInclude(p => p.Alarms)
            .ToListAsync();
    }
    
    public async Task<bool> AcknowledgeAlarm(int alarmId, bool acknowledged)
    {
        PlateAlarm? alarm = await dbContext.PlateAlarms.FirstOrDefaultAsync(a => a.Id == alarmId);
        if (alarm != null)
        {
            alarm.Acknowledged = acknowledged;
            await dbContext.SaveChangesAsync();
            return true;
        }
        return false;
    }
}