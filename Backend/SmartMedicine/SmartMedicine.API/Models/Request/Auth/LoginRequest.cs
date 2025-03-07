namespace SmartMedicine.API.Models.Request.Auth;

public class LoginRequest
{
    public string UserName { get; init; }
    public string Password { get; init; }
}