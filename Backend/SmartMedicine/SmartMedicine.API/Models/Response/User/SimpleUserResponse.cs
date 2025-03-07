namespace SmartMedicine.API.Models.Response.User;

public class SimpleUserResponse
{
    public int Id { get; set; }
    public string UserName { get; set; } = null!;
    public string FullName { get; set; } = null!;
    public string ProfileImage { get; set; } = null!;
    public string Email { get; set; } = null!;
    public IEnumerable<string> Roles { get; set; } = null!;
    public int? AlarmCount { get; set; }
}