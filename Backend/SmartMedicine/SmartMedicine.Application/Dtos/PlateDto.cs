namespace SmartMedicine.Application.Dtos;

public class PlateDto
{
    public int Id { get; set; }
    public string IMEI { get; set; } = string.Empty;
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public bool Identify { get; set; }
    
    public PlateGroupDto? Group { get; set; }
    public List<PlateDataDto> Data { get; set; } = null!;
    public List<PlateAlarmDto> Alarms { get; set; } = null!;
}