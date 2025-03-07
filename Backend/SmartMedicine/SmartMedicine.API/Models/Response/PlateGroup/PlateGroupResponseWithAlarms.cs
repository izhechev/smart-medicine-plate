using SmartMedicine.API.Models.Response.PlateAlarm;
using SmartMedicine.API.Models.Response.PlateGroupThreshold;

namespace SmartMedicine.API.Models.Response.PlateGroup;

public class PlateGroupResponseWithAlarms
{
    public int Id { get; set; }
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public List<PlateAlarmsResponse> Plates { get; set; } = null!;
    public PlateGroupThresholdResponse? Threshold { get; set; }
}