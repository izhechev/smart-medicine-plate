using SmartMedicine.Application.Dtos;
using SmartMedicine.Domain.Repositories;

namespace SmartMedicine.Application.Services;

public class PlateDataService(IPlateDataRepository plateDataRepository)
{
    public async Task<List<PlateDataDto>> GetPlateDataForPlateAsync(int plateId)
    {
        return (await plateDataRepository.GetPlateDataForPlateAsync(plateId))
            .Select(pd => new PlateDataDto
            {
                Id = pd.Id,
                Time = pd.Time,
                Temperature = pd.Temperature,
                Humidity = pd.Humidity,
                Light = pd.Light,
                GForce = pd.GForce,
                BatteryPercentage = pd.BatteryPercentage,
                BreachedThresholds = (ThresholdsDto)pd.BreachedThresholds
            }).ToList();
    }
}