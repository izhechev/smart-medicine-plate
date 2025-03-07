namespace SmartMedicine.Domain.Models;

public enum PlateMessageType
{
    Empty,
    Identify,
    TemperatureThresholdBreached,
    HumidityThresholdBreached,
    LightThresholdBreached,
    BatteryThresholdBreached
}