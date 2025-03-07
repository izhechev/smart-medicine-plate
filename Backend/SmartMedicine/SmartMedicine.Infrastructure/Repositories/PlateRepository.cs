using Microsoft.EntityFrameworkCore;
using SmartMedicine.Domain.Exceptions;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Database;

namespace SmartMedicine.Infrastructure.Repositories;

public class PlateRepository(SmartMedicineDbContext dbContext) : IPlateRepository
{
    public async Task<Plate?> GetPlateAsync(int id, bool group = false, bool latestData = false, bool alarms = false)
    {
        IQueryable<Plate> query = dbContext.Plates.AsQueryable();
    
        if (group)
        {
            query = query
                .Include(p => p.Group)
                .ThenInclude(g => g.Threshold)
                .Include(p => p.Group)
                .ThenInclude(g => g.Plates)
                .Include(plate => plate.Data);
        }

        if (latestData)
        {
            query = query.Include(p => p.Data);
        }
        
        if (alarms)
        {
            query = query.Include(p => p.Alarms);
        }

        Plate? plate = await query.AsSplitQuery().Include(plate => plate.Data).FirstOrDefaultAsync(p => p.Id == id);

        if (latestData && plate?.Data != null)
        {
            plate.Data = plate.Data
                .OrderByDescending(data => data.Time)
                .Take(1)
                .ToList();
        }

        return plate;
    }

    public Task<Plate?> GetPlateWithPlateGroupAsync(int id)
    {
        return dbContext.Plates.Include(p => p.Group).FirstOrDefaultAsync(p => p.Id == id);
    }

    public async Task<List<Plate>> GetPlatesAsync()
    {
        return await dbContext.Plates.ToListAsync();
    }

    public async Task<List<Plate>> GetPlatesByGroupAsync(int groupId)
    {
        return await dbContext.Plates.Where(p => p.PlateGroupId == groupId).ToListAsync();
    }

    public async Task<Plate> CreatePlateAsync(Plate plate)
    {
        Plate? imeiPlate = await dbContext.Plates.FirstOrDefaultAsync(p => p.IMEI == plate.IMEI);
        
        if (imeiPlate is not null) throw new DuplicateIMEIException();
        
        PlateGroup? plateGroup = await dbContext.PlateGroups.FindAsync(plate.PlateGroupId);
        
        if (plateGroup is null) throw new PlateGroupNotFoundException();
        
        plate.Group = plateGroup;
        
        await dbContext.Plates.AddAsync(plate);
        await dbContext.SaveChangesAsync();
        return plate;
    }

    public async Task<Plate> UpdatePlateAsync(Plate plate)
    {
        if (await dbContext.Plates.AnyAsync(p => p.IMEI == plate.IMEI && p.Id != plate.Id)) throw new DuplicateIMEIException();
        if (await dbContext.PlateGroups.FindAsync(plate.PlateGroupId) is null) throw new PlateGroupNotFoundException();
        
        Plate? existingPlate = await dbContext.Plates.FindAsync(plate.Id);
        
        if (existingPlate is null) throw new PlateNotFoundException();
        
        dbContext.Entry(existingPlate).CurrentValues.SetValues(plate);
        
        await dbContext.SaveChangesAsync();

        return plate;
    }

    public async Task DeletePlateAsync(int id)
    {
        Plate? plate = await dbContext.Plates.FindAsync(id);
        if (plate is not null)
        {
            dbContext.Plates.Remove(plate);
            await dbContext.SaveChangesAsync();
        }
    }
}