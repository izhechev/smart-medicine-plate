namespace SmartMedicine.API.Models.Response.Plate;

public class SimplePlateResponse
{
    public int Id { get; set; }
    public string IMEI { get; set; } = string.Empty;
    public string Name { get; set; } = string.Empty;
    public string Description { get; set; } = string.Empty;
    public bool Identify { get; set; }
}