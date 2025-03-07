using SmartMedicine.Domain.Exceptions;

namespace SmartMedicine.Domain.Handlers;

public static class IMEIHandler
{
    public static bool IsValidIMEISerialNumber(string imei)
    {
        return imei.Length == 6 && imei.All(char.IsDigit);
    }
}