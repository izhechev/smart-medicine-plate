using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using SmartMedicine.API.Models.Response.PlateData;
using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Services;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api/Plate/{id:int}/[controller]")]
public class PlateDataController(ILogger<BaseController> logger, PlateDataService plateDataService) : BaseController(logger)
{
    [HttpGet]
    [ProducesResponseType<List<PlateDataResponse>>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<IEnumerable<PlateDataResponse>>, NotFound>> GetPlateDataForPlateAsync(int id)
    {
        List<PlateDataDto> plateData = await plateDataService.GetPlateDataForPlateAsync(id);

        return TypedResults.Ok(plateData.Select(pd => new PlateDataResponse
        {
            Time = pd.Time,
            Temperature = pd.Temperature,
            Humidity = pd.Humidity,
            Light = pd.Light,
            GForce = pd.GForce,
            BatteryPercentage = pd.BatteryPercentage,
            // BreachedThresholds is a flag enum, so we need to convert it to a string array
            BreachedThresholds = pd.BreachedThresholds == 0 ? [] : pd.BreachedThresholds.ToString()?.Split(", ").ToArray() ?? [],
        }));
    }
}