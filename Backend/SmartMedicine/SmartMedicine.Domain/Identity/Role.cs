using Microsoft.AspNetCore.Identity;

namespace SmartMedicine.Domain.Identity;

public class Role : IdentityRole<int>
{
    public virtual ICollection<UserRole> UserRoles { get; set; }
}