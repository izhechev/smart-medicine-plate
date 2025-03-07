using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.Options;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Database;
using SmartMedicine.Infrastructure.Options;

namespace SmartMedicine.Infrastructure.Repositories;

public class PlateDataRepository(SmartMedicineDbContext dbContext, IOptions<DataRetentionSettings> dataRetentionSettings) : IPlateDataRepository
{
    public Task<List<PlateData>> GetPlateDataForPlateAsync(int plateId)
    {
        long cutoffDate = DateTimeOffset.UtcNow.AddDays(-dataRetentionSettings.Value.DataRetentionDays).ToUnixTimeSeconds();
        return dbContext.PlateData
            .Where(pd => pd.PlateId == plateId && pd.Time > cutoffDate)
            .ToListAsync();
    }
}