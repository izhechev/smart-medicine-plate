namespace SmartMedicine.API.Models.Response.PlateAlarm;

public class PlateGroupAlarmsResponse
{
    public int Id { get; set; }
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public List<PlateAlarmsResponse> Plates { get; set; } = [];
}