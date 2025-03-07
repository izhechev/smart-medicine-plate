using SmartMedicine.API.Models.Response.PlateAlarm;
using SmartMedicine.API.Models.Response.PlateData;
using SmartMedicine.API.Models.Response.PlateGroup;

namespace SmartMedicine.API.Models.Response.Plate;

public class PlateWithPlateGroupAndDataAndAlarmsResponse
{
    public int Id { get; set; }
    public string IMEI { get; set; } = string.Empty;
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public bool Identify { get; set; }
    public PlateGroupResponse Group { get; set; } = null!;
    public List<PlateDataResponse> Data { get; set; } = null!;
    public List<AlarmResponse> Alarms { get; set; } = null!;
}