using Microsoft.EntityFrameworkCore;
using Microsoft.EntityFrameworkCore.ChangeTracking;
using SmartMedicine.Domain.Exceptions;
using SmartMedicine.Domain.Models;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Database;

namespace SmartMedicine.Infrastructure.Repositories;

public class PlateGroupRepository(SmartMedicineDbContext dbContext) : IPlateGroupRepository
{
    public Task<PlateGroup?> GetPlateGroupAsync(int id, bool thresholds = false, bool plates = false, bool alarms = false)
    {
        IQueryable<PlateGroup> query = dbContext.PlateGroups;
        
        if (thresholds)
        {
            query = query.Include(g => g.Threshold);
        }
        
        if (plates)
        {
            query = query.Include(g => g.Plates);
            
            if (alarms)
            {
                query = query.Include(g => g.Plates)
                    .ThenInclude(p => p.Alarms);
            }
        }
        
        return query.FirstOrDefaultAsync(g => g.Id == id);
    }

    public Task<PlateGroup?> GetPlateGroupByPlateAsync(int id)
    {
        return dbContext.Plates
            .Where(p => p.Id == id)
            .Select(p => p.Group)
            .FirstOrDefaultAsync();
    }

    public Task<List<PlateGroup>> GetPlateGroupsAsync()
    {
        return dbContext.PlateGroups.ToListAsync();
    }

    public async Task<PlateGroup> CreatePlateGroupAsync(PlateGroup plateGroup)
    {
        await dbContext.PlateGroups.AddAsync(plateGroup);
        await dbContext.SaveChangesAsync();

        plateGroup.Threshold.PlateGroupId = plateGroup.Id;
        await dbContext.SaveChangesAsync();
        
        return plateGroup;
    }

    public async Task<PlateGroup> UpdatePlateGroupAsync(PlateGroup plateGroup)
    {
        PlateGroup? existingPlateGroup = await dbContext.PlateGroups
            .FirstOrDefaultAsync(g => g.Id == plateGroup.Id);
        
        if (existingPlateGroup is null) throw new PlateGroupNotFoundException();
        
        existingPlateGroup.Name = plateGroup.Name;
        existingPlateGroup.Description = plateGroup.Description;
        
        await dbContext.SaveChangesAsync();
        
        return plateGroup;
    }

    public async Task DeletePlateGroupAsync(int id)
    {
        PlateGroup? plateGroup = await dbContext.PlateGroups.FindAsync(id);
        if (plateGroup is not null)
        {
            dbContext.PlateGroups.Remove(plateGroup);
            await dbContext.SaveChangesAsync();
        }
    }
    
    public async Task MovePlatesToGroupAsync(int groupId, List<int> plateIds)
    {
        PlateGroup? group = await dbContext.PlateGroups
            .Include(g => g.Plates)
            .FirstOrDefaultAsync(g => g.Id == groupId);

        if (group is not null)
        {
            List<Plate> plates = await dbContext.Plates
                .Where(p => plateIds.Contains(p.Id))
                .ToListAsync();

            foreach (Plate plate in plates)
            {
                plate.Group = group;
            }

            await dbContext.SaveChangesAsync();
        }
    }
}