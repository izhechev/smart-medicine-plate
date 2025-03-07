using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Repositories;

public interface IPlateDataRepository
{
    Task<List<PlateData>> GetPlateDataForPlateAsync(int plateId);
}