namespace SmartMedicine.Application.Dtos;

[Flags]
public enum ThresholdsDto
{
    MinBatteryPercentage = 1,
    MaxBatteryPercentage = 2,
    MinLight = 4,
    MaxLight = 8,
    MinGForce = 16,
    MaxGForce = 32,
    MinTemperature = 64,
    MaxTemperature = 128,
    MinHumidity = 256,
    MaxHumidity = 512
}