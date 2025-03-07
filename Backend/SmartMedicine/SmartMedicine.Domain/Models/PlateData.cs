namespace SmartMedicine.Domain.Models;

public class PlateData
{
    public int Id { get; set; }
    public int PlateId { get; set; }
    public long Time { get; set; }
    public double BatteryPercentage { get; set; }
    public double Light { get; set; }
    public double GForce { get; set; }
    public double Temperature { get; set; }
    public double Humidity { get; set; }
    public Thresholds BreachedThresholds { get; set; }
    
    public Plate Plate { get; set; } = null!;
}