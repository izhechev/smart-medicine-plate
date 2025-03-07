using SmartMedicine.API.Models.Response.Plate;
using SmartMedicine.API.Models.Response.PlateGroupThreshold;

namespace SmartMedicine.API.Models.Response.PlateGroup;

public class PlateGroupResponse
{
    public int Id { get; set; }
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public List<SimplePlateResponse> Plates { get; set; } = null!;
    public PlateGroupThresholdResponse? Threshold { get; set; }
}