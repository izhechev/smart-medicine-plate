using Microsoft.AspNetCore.DataProtection;
using Microsoft.AspNetCore.Identity;
using Microsoft.EntityFrameworkCore;
using Microsoft.OpenApi.Models;
using SmartMedicine.API.Extensions;
using SmartMedicine.API.Middlewares;
using SmartMedicine.CoAP;
using SmartMedicine.Domain.Identity;
using SmartMedicine.Domain.Models;
using SmartMedicine.Infrastructure.Database;
using Swashbuckle.AspNetCore.Filters;

WebApplicationBuilder builder = WebApplication.CreateBuilder(args);

builder.Services.AddDependencies();
builder.Services.AddControllers();
builder.Services.AddSmartMedicineOptions(builder.Configuration);

builder.Services.AddCors(options =>
{
    options.AddPolicy("CorsPolicy",
        corsPolicyBuilder => corsPolicyBuilder.WithOrigins(builder.Configuration["Cors:AllowedOrigins"]?.Split(",") ?? Array.Empty<string>())
            .AllowAnyMethod()
            .AllowAnyHeader()
    );
});

builder.Services.AddDataProtection().PersistKeysToDbContext<SmartMedicineDbContext>();

builder.Services.AddAuthentication(IdentityConstants.BearerScheme)
    .AddBearerToken(IdentityConstants.BearerScheme, options =>
    {
        options.BearerTokenExpiration = TimeSpan.FromDays(1);
        options.RefreshTokenExpiration = TimeSpan.FromDays(30);
    });
builder.Services.AddAuthorizationBuilder();

string connectionString = builder.Configuration["MySQL:ConnectionString"] ?? throw new InvalidOperationException("MySQL connection string is not configured.");

builder.Services.AddDbContext<SmartMedicineDbContext>(options =>
{
    options.UseMySql(connectionString, ServerVersion.AutoDetect(connectionString), mySqlDbContextOptionsBuilder =>
    {
        mySqlDbContextOptionsBuilder.MigrationsAssembly("SmartMedicine.API");
    });
});

builder.Services.AddIdentityCore<User>(options =>
    {
        options.Lockout.MaxFailedAccessAttempts = 10;
        options.Lockout.DefaultLockoutTimeSpan = TimeSpan.FromMinutes(10);
        options.User.RequireUniqueEmail = true;
    })
    .AddRoles<Role>()
    .AddRoleManager<RoleManager<Role>>()
    .AddEntityFrameworkStores<SmartMedicineDbContext>()
    .AddApiEndpoints();

builder.Services.AddEndpointsApiExplorer();
builder.Services.AddSwaggerGen(options =>
{
    options.AddSecurityDefinition("oauth2", new OpenApiSecurityScheme
    {
        In = ParameterLocation.Header,
        Name = "Authorization",
        Type = SecuritySchemeType.ApiKey
    });
    
    options.OperationFilter<SecurityRequirementsOperationFilter>();
});

WebApplication app = builder.Build();

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}

app.UsePathBase(new PathString("/api"));

app.UseCors("CorsPolicy");

app.MapControllers();

app.UseAuthentication();
app.UseAuthorization();

app.UseMiddleware<ExceptionMiddleware>();
app.UseMiddleware<RequestLoggerMiddleware>();

using (IServiceScope scope = app.Services.CreateScope())
{
    SmartMedicineDbContext database = scope.ServiceProvider.GetRequiredService<SmartMedicineDbContext>();
    if (database.Database.GetPendingMigrations().Any())
    {
        database.Database.Migrate();
    }

    // add default user to the database
    UserManager<User> userManager = scope.ServiceProvider.GetRequiredService<UserManager<User>>();
    if (userManager.Users.All(user => user.UserName != "admin"))
    {
        app.Logger.LogInformation("Creating default user...");
        await userManager.CreateAsync(
            new User
            {
                UserName = "admin", FullName = "Administrator", Email = "admin@ericsson.com",
                ProfileImage = "https://gravatar.com/avatar/admin"
            }, "Admin123!");
    }
    else
    {
        app.Logger.LogInformation("Default user already exists.");
    }

    RoleManager<Role> roleManager = scope.ServiceProvider.GetRequiredService<RoleManager<Role>>();
    if (roleManager.Roles.All(role => role.Name != "Admin"))
    {
        app.Logger.LogInformation("Creating default role...");
        await roleManager.CreateAsync(new Role { Name = "Admin" });
    }
    if (roleManager.Roles.All(role => role.Name != "Admin"))
    {
        app.Logger.LogInformation("Creating default role...");
        await roleManager.CreateAsync(new Role { Name = "Admin" });
    }

    if (userManager.Users.Any(user => user.UserName == "admin"))
    {
        User? admin = await userManager.FindByNameAsync("admin");
        if (admin is null)
        {
            app.Logger.LogWarning("Default user not found.");
            return;
        }
        if (!await userManager.IsInRoleAsync(admin, "Admin"))
        {
            await userManager.AddToRoleAsync(admin, "Admin");
        }
    }
    else
    {
        app.Logger.LogWarning("Default user not found.");
    }
    
    string defaultPlateGroup = builder.Configuration["DefaultPlateGroup"] ?? "Newly Registered Plates";
    PlateGroup? plateGroup = await database.PlateGroups.FindAsync(1);
    if (plateGroup is null)
    {
        app.Logger.LogInformation("Creating default group...");
        await database.PlateGroups.AddAsync(new PlateGroup { 
            Id = 1, 
            Name = defaultPlateGroup, 
            Description = "This group contains all newly registered plates.",
            ThresholdId = 1,
            Threshold = new PlateGroupThreshold
            {
                Id = 1,
                PlateGroupId = 1,
                BatteryPercentageMin = 20,
                BatteryPercentageMax = 100,
                LightMin = 0,
                LightMax = 2,
                GForceMin = 0,
                GForceMax = 2,
                TemperatureMin = 10,
                TemperatureMax = 30,
                HumidityMin = 25,
                HumidityMax = 50
            }
        });
        await database.SaveChangesAsync();
    }
    else
    {
        if (plateGroup.Name != defaultPlateGroup)
        {
            plateGroup.Name = defaultPlateGroup;
            plateGroup.Description = "This group contains all newly registered plates.";
            await database.SaveChangesAsync();
        }
        app.Logger.LogInformation("Default group already exists.");
    }
}

await CoAPServer.Start(app.Logger, app.Services);

app.Run();

