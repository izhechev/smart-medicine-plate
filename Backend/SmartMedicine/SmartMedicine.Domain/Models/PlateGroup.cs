namespace SmartMedicine.Domain.Models;

public class PlateGroup
{
    public int Id { get; set; }
    public int ThresholdId { get; set; }
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    
    public List<Plate> Plates { get; set; } = null!;
    public PlateGroupThreshold Threshold { get; set; } = null!;
}