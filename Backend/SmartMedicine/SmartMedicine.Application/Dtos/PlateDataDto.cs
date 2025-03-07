namespace SmartMedicine.Application.Dtos;

public class PlateDataDto
{
    public int Id { get; set; }
    public long Time { get; set; }
    public double BatteryPercentage { get; set; }
    public double Light { get; set; }
    public double GForce { get; set; }
    public double Temperature { get; set; }
    public double Humidity { get; set; }
    public ThresholdsDto? BreachedThresholds { get; set; }
    
    public PlateDto? Plate { get; set; } = null!;
}