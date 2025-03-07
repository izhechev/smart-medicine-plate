using Microsoft.AspNetCore.Identity;

namespace SmartMedicine.Domain.Identity;

public class User : IdentityUser<int>
{
    [PersonalData]
    public string FullName { get; set; }

    [PersonalData]
    public string ProfileImage { get; set; }
    
    public bool AccessPending { get; set; }
    
    public virtual ICollection<UserRole> UserRoles { get; set; }
}