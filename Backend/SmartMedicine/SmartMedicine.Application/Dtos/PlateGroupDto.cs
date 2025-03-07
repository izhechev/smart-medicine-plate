namespace SmartMedicine.Application.Dtos;

public class PlateGroupDto
{
    public int Id { get; set; }
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    
    public List<PlateDto> Plates { get; set; } = null!;
    public PlateGroupThresholdDto? Threshold { get; set; } = null!;
}