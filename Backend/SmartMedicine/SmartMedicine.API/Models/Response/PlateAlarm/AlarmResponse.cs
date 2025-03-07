using SmartMedicine.Application.Dtos;

namespace SmartMedicine.API.Models.Response.PlateAlarm;

public class AlarmResponse
{
    public int Id { get; set; }
    public long Time { get; set; }
    public double Value { get; set; }
    public double Threshold { get; set; }
    public ThresholdsDto BreachedThreshold { get; set; }
    public bool Acknowledged { get; set; }
}