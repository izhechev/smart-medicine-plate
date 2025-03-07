namespace SmartMedicine.API.Models.Request.Auth;

public class ChangePasswordRequest
{
    public string CurrentPassword { get; init; }
    public string NewPassword { get; init; }
}