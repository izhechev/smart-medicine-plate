namespace SmartMedicine.Domain.Models;

public class Plate
{
    public int Id { get; set; }
    public int PlateGroupId { get; set; }
    public string IMEI { get; set; } = string.Empty;
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public bool Identify { get; set; }
    
    public PlateGroup Group { get; set; } = null!;
    public List<PlateData> Data { get; set; } = null!;
    public List<PlateMessage> Messages { get; set; } = null!;
    public List<PlateAlarm> Alarms { get; set; } = null!;
}