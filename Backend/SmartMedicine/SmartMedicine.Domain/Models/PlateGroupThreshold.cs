namespace SmartMedicine.Domain.Models;

public class PlateGroupThreshold
{
    public int Id { get; set; }
    public int PlateGroupId { get; set; }
    public double BatteryPercentageMin { get; set; }
    public double BatteryPercentageMax { get; set; }
    public double LightMin { get; set; }
    public double LightMax { get; set; }
    public double GForceMin { get; set; }
    public double GForceMax { get; set; }
    public double TemperatureMin { get; set; }
    public double TemperatureMax { get; set; }
    public double HumidityMin { get; set; }
    public double HumidityMax { get; set; }
    
    public PlateGroup Group { get; set; } = null!;
}