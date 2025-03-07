using Microsoft.AspNetCore.DataProtection.EntityFrameworkCore;
using Microsoft.AspNetCore.Identity;
using Microsoft.AspNetCore.Identity.EntityFrameworkCore;
using Microsoft.EntityFrameworkCore;
using SmartMedicine.Domain.Identity;
using SmartMedicine.Domain.Models;

namespace SmartMedicine.Infrastructure.Database;

public class SmartMedicineDbContext(DbContextOptions options) : IdentityDbContext<User, Role, int, IdentityUserClaim<int>, UserRole, IdentityUserLogin<int>, IdentityRoleClaim<int>, IdentityUserToken<int>>(options), IDataProtectionKeyContext
{
    //Used to store identity sessions
    public DbSet<DataProtectionKey> DataProtectionKeys { get; set; } = null!;
    
    public DbSet<Plate> Plates { get; set; } = null!;
    public DbSet<PlateGroup> PlateGroups { get; set; } = null!;
    public DbSet<PlateGroupThreshold> PlateGroupThresholds { get; set; } = null!;
    public DbSet<PlateData> PlateData { get; set; } = null!;
    public DbSet<PlateMessage> PlateMessages { get; set; } = null!;
    public DbSet<PlateAlarm> PlateAlarms { get; set; } = null!;

    protected override void OnModelCreating(ModelBuilder builder)
    {
        base.OnModelCreating(builder);

        builder.ApplyConfigurationsFromAssembly(typeof(SmartMedicineDbContext).Assembly);
        
        ConfigIdentityTables(builder);
        
        builder.Entity<Plate>(plate =>
        {
            plate.HasMany(p => p.Data)
                .WithOne(d => d.Plate)
                .HasForeignKey(d => d.PlateId)
                .OnDelete(DeleteBehavior.Cascade);

            plate.HasOne(p => p.Group)
                .WithMany(g => g.Plates)
                .HasForeignKey(p => p.PlateGroupId)
                .OnDelete(DeleteBehavior.Cascade);

            plate.HasMany(p => p.Messages)
                .WithOne(m => m.Plate)
                .HasForeignKey(m => m.PlateId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<PlateGroup>(group =>
        {
            group.HasMany(g => g.Plates)
                .WithOne(p => p.Group)
                .HasForeignKey(p => p.PlateGroupId)
                .OnDelete(DeleteBehavior.Cascade);

            group.HasOne(g => g.Threshold)
                .WithOne(t => t.Group)
                .HasForeignKey<PlateGroupThreshold>(t => t.PlateGroupId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<PlateGroupThreshold>(threshold =>
        {
            threshold.HasOne(t => t.Group)
                .WithOne(g => g.Threshold)
                .HasForeignKey<PlateGroup>(g => g.ThresholdId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<PlateData>(data =>
        {
            data.HasOne(d => d.Plate)
                .WithMany(p => p.Data)
                .HasForeignKey(d => d.PlateId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<PlateMessage>(message =>
        {
            message.HasOne(m => m.Plate)
                .WithMany(p => p.Messages)
                .HasForeignKey(m => m.PlateId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<PlateAlarm>(alarm =>
        {
            alarm.HasOne(a => a.Plate)
                .WithMany(p => p.Alarms)
                .HasForeignKey(a => a.PlateId)
                .OnDelete(DeleteBehavior.Cascade);
        });

        builder.Entity<User>(user =>
        {
            user.HasMany(u => u.UserRoles)
                .WithOne(ur => ur.User)
                .HasForeignKey(ur => ur.UserId)
                .IsRequired();
        });

        builder.Entity<Role>(role =>
        {
            role.HasMany(r => r.UserRoles)
                .WithOne(ur => ur.Role)
                .HasForeignKey(ur => ur.RoleId)
                .IsRequired();
        });
    }

    private static void ConfigIdentityTables(ModelBuilder builder)
    {
        builder.Entity<User>().ToTable("Users");
        builder.Entity<Role>().ToTable("Roles");
        builder.Entity<UserRole>().ToTable("UserRoles");
        builder.Entity<IdentityRoleClaim<int>>().ToTable("RoleClaims");
        builder.Entity<IdentityUserLogin<int>>().ToTable("UserLogins");
        builder.Entity<IdentityUserToken<int>>().ToTable("UserTokens");
        builder.Entity<IdentityUserClaim<int>>().ToTable("UserClaims");
    }
}