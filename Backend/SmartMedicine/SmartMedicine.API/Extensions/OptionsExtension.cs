using SmartMedicine.Infrastructure.Options;

namespace SmartMedicine.API.Extensions;

public static class OptionsExtension
{
    public static void AddSmartMedicineOptions(this IServiceCollection services, IConfiguration configuration)
    {
        services.Configure<ThresholdSettings>(configuration.GetSection("Thresholds"));
        services.Configure<DataRetentionSettings>(configuration.GetSection("DataRetention"));
    }
}