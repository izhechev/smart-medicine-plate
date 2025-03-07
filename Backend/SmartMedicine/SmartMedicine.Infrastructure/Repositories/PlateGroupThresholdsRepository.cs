using Microsoft.EntityFrameworkCore;
using SmartMedicine.Domain.Exceptions;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Database;

namespace SmartMedicine.Infrastructure.Repositories;

public class PlateGroupThresholdRepository(SmartMedicineDbContext dbContext) : IPlateGroupThresholdRepository
{
    public Task<PlateGroupThreshold?> GetPlateGroupThresholdAsync(int id)
    {
        return dbContext.PlateGroupThresholds.FirstOrDefaultAsync(t => t.Id == id);
    }

    public Task<PlateGroupThreshold?> GetPlateGroupThresholdByPlateGroupAsync(int plateGroupId)
    {
        return dbContext.PlateGroupThresholds.FirstOrDefaultAsync(t => t.PlateGroupId == plateGroupId);
    }

    public Task<List<PlateGroupThreshold>> GetPlateGroupThresholdsAsync()
    {
        return dbContext.PlateGroupThresholds.ToListAsync();
    }
    
    public async Task<PlateGroupThreshold> UpdatePlateGroupThresholdAsync(int groupId, PlateGroupThreshold plateGroupThreshold)
    {
        PlateGroupThreshold? existingPlateGroupThreshold = await dbContext.PlateGroupThresholds
            .FirstOrDefaultAsync(t => t.PlateGroupId == groupId);
        
        if (existingPlateGroupThreshold is null) throw new PlateGroupThresholdNotFoundException();
        
        existingPlateGroupThreshold.BatteryPercentageMin = plateGroupThreshold.BatteryPercentageMin;
        existingPlateGroupThreshold.BatteryPercentageMax = plateGroupThreshold.BatteryPercentageMax;
        existingPlateGroupThreshold.TemperatureMin = plateGroupThreshold.TemperatureMin;
        existingPlateGroupThreshold.TemperatureMax = plateGroupThreshold.TemperatureMax;
        existingPlateGroupThreshold.HumidityMin = plateGroupThreshold.HumidityMin;
        existingPlateGroupThreshold.HumidityMax = plateGroupThreshold.HumidityMax;
        existingPlateGroupThreshold.LightMin = plateGroupThreshold.LightMin;
        existingPlateGroupThreshold.LightMax = plateGroupThreshold.LightMax;
        existingPlateGroupThreshold.GForceMin = plateGroupThreshold.GForceMin;
        existingPlateGroupThreshold.GForceMax = plateGroupThreshold.GForceMax;
        
        await dbContext.SaveChangesAsync();
        
        return plateGroupThreshold;
    }
}