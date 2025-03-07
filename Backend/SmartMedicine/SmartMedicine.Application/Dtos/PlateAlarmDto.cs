namespace SmartMedicine.Application.Dtos;

public class PlateAlarmDto
{
    public int Id { get; set; }
    public long Time { get; set; }
    public double Value { get; set; }
    public double Threshold { get; set; }
    public ThresholdsDto BreachedThreshold { get; set; }
    public bool Acknowledged { get; set; }
}