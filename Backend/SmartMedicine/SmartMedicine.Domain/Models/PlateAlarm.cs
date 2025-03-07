namespace SmartMedicine.Domain.Models;

public class PlateAlarm
{
    public int Id { get; set; }
    public int PlateId { get; set; }
    public long Time { get; set; }
    public double Value { get; set; }
    public double Threshold { get; set; }
    public Thresholds BreachedThreshold { get; set; }
    public bool Acknowledged { get; set; }
    
    public Plate Plate { get; set; } = null!;
}