namespace SmartMedicine.Domain.Models;

public class PlateMessage
{
    public int Id { get; set; }
    public int PlateId { get; set; }
    public long CreatedTimestamp { get; set; }
    public long SentTimestamp { get; set; }
    public PlateMessageType Type { get; set; }
    
    public Plate Plate { get; set; } = null!;
}