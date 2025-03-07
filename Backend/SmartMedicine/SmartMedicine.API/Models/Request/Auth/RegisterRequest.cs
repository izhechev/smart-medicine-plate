namespace SmartMedicine.API.Models.Request.Auth;

public class RegisterRequest
{
    public required string UserName { get; init; }
    public required string FullName { get; init; }
    public required string Email { get; init; }
    public required string ProfileImage { get; init; }
    public required string Password { get; init; }
}