namespace SmartMedicine.API.Models.Response.PlateAlarm;

public class PlateAlarmsResponse
{
    public int Id { get; set; }
    public string Name { get; set; }
    public string Description { get; set; }
    public string IMEI { get; set; }
    public List<AlarmResponse> Alarms { get; set; } = [];
}