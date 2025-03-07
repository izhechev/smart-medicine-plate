namespace SmartMedicine.API.Models.Request.Plate;

public class PlateUpdateRequest
{
    public string? IMEI { get; set; } = null!;
    public string? Name { get; set; } = null!;
    public string? Description { get; set; } = null!;
    public bool? Identify { get; set; }
    public int? GroupId { get; set; }
}