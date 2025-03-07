using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using SmartMedicine.API.Models.Response.PlateGroupThreshold;
using SmartMedicine.Application.Dtos;
using SmartMedicine.Application.Services;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api/PlateGroup/{groupId:int}/[controller]")]
public class PlateGroupThresholdController(ILogger<BaseController> logger, PlateGroupThresholdService plateGroupThresholdsService) : BaseController(logger)
{
    [HttpGet]
    [ProducesResponseType<List<PlateGroupThresholdResponse>>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<PlateGroupThresholdResponse>, NotFound>> GetPlateGroupThresholdByGroupIdAsync(int groupId)
    {
        PlateGroupThresholdDto? plateGroupThreshold = await plateGroupThresholdsService.GetPlateGroupThresholdByPlateGroupAsync(groupId);
        
        if (plateGroupThreshold == null)
        {
            return TypedResults.NotFound();
        }
        
        return TypedResults.Ok(new PlateGroupThresholdResponse
        {
            BatteryPercentageMin = plateGroupThreshold.BatteryPercentageMin,
            BatteryPercentageMax = plateGroupThreshold.BatteryPercentageMax,
            TemperatureMin = plateGroupThreshold.TemperatureMin,
            TemperatureMax = plateGroupThreshold.TemperatureMax,
            HumidityMin = plateGroupThreshold.HumidityMin,
            HumidityMax = plateGroupThreshold.HumidityMax,
            LightMin = plateGroupThreshold.LightMin,
            LightMax = plateGroupThreshold.LightMax,
            GForceMin = plateGroupThreshold.GForceMin,
            GForceMax = plateGroupThreshold.GForceMax
        });
    }
    
    [HttpPut]
    [ProducesResponseType(StatusCodes.Status204NoContent)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<NoContent, NotFound>> UpdatePlateGroupThresholdByGroupIdAsync(int groupId, PlateGroupThresholdResponse plateGroupThresholdResponse)
    {
        PlateGroupThresholdDto? plateGroupThreshold = await plateGroupThresholdsService.GetPlateGroupThresholdByPlateGroupAsync(groupId);
        
        if (plateGroupThreshold == null)
        {
            return TypedResults.NotFound();
        }
        
        plateGroupThreshold.BatteryPercentageMin = plateGroupThresholdResponse.BatteryPercentageMin;
        plateGroupThreshold.BatteryPercentageMax = plateGroupThresholdResponse.BatteryPercentageMax;
        plateGroupThreshold.TemperatureMin = plateGroupThresholdResponse.TemperatureMin;
        plateGroupThreshold.TemperatureMax = plateGroupThresholdResponse.TemperatureMax;
        plateGroupThreshold.HumidityMin = plateGroupThresholdResponse.HumidityMin;
        plateGroupThreshold.HumidityMax = plateGroupThresholdResponse.HumidityMax;
        plateGroupThreshold.LightMin = plateGroupThresholdResponse.LightMin;
        plateGroupThreshold.LightMax = plateGroupThresholdResponse.LightMax;
        plateGroupThreshold.GForceMin = plateGroupThresholdResponse.GForceMin;
        plateGroupThreshold.GForceMax = plateGroupThresholdResponse.GForceMax;
        
        await plateGroupThresholdsService.UpdatePlateGroupThresholdAsync(groupId, plateGroupThreshold);
        
        return TypedResults.NoContent();
    }
    
}