namespace SmartMedicine.API.Models.Request.Plate;

public class PlateCreateRequest
{
    public string IMEI { get; set; } = null!;
    public string Name { get; set; } = null!;
    public string Description { get; set; } = null!;
    public int GroupId { get; set; }
}