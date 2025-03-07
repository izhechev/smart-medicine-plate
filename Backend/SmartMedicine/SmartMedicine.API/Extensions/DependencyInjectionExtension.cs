using SmartMedicine.Application.Services;
using SmartMedicine.Domain.Decoder;
using SmartMedicine.Domain.Repositories;
using SmartMedicine.Infrastructure.Repositories;

namespace SmartMedicine.API.Extensions;

public static class DependencyInjectionExtension
{
    public static void AddDependencies(this IServiceCollection services)
    {
        services.AddScoped<IPlateGroupRepository, PlateGroupRepository>();
        services.AddScoped<IPlateRepository, PlateRepository>();
        services.AddScoped<IPlateGroupThresholdRepository, PlateGroupThresholdRepository>();
        services.AddScoped<IPlateDataRepository, PlateDataRepository>();
        services.AddScoped<PlateGroupService>();
        services.AddScoped<PlateService>();
        services.AddScoped<PlateGroupThresholdService>();
        services.AddScoped<PlateDataService>();
        services.AddScoped<PlateAlarmsService>();
        services.AddScoped<IPlateAlarmsRepository, PlateAlarmsRepository>();
    }
}