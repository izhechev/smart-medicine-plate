using SmartMedicine.Domain.Models;

namespace SmartMedicine.Domain.Decoder;

public static class PlateMessageDecoder
{
    public static void DecodeData(byte[] payload, out int imei, out PlateData plateData)
    {
        string bits = HexToBinary(BitConverter.ToString(payload).Replace("-", ""));
        
        string imeiBits = bits.Substring(0, 20);
        string dateBits = bits.Substring(20, 32);
        string lightBits = bits.Substring(20 + 32, 4);
        string temperatureBits = bits.Substring(20 + 32 + 4, 8);
        string humidityBits = bits.Substring(20 + 32 + 4 + 8, 8);
        string batteryBits = bits.Substring(20 + 32 + 4 + 8 + 8, 7);
        string gForceBits = bits.Substring(20 + 32 + 4 + 8 + 8 + 7, 1);

        const long timeOffset = 1704067200; // The epoch time from 2024-01-01 00:00:00

        imei = Convert.ToInt32(imeiBits, 2);
        plateData = new PlateData
        {
            Time = Convert.ToInt32(dateBits, 2) + timeOffset,
            Light = Math.Clamp(Convert.ToInt32(lightBits, 2), 0, 15),
            Temperature = Convert.ToInt32(temperatureBits, 2) * (100.0 / 255.0) - 20.0,
            Humidity = Convert.ToInt32(humidityBits, 2) * (100.0 / 255.0),
            BatteryPercentage = Math.Clamp(Convert.ToInt32(batteryBits, 2), 0, 100),
            GForce = Math.Clamp(Convert.ToInt32(gForceBits, 2), 0, 1)
        };
    }

    private static string HexToBinary(string hexString)
    {
        // Convert the hexadecimal string to a byte array
        byte[] byteArray = Convert.FromHexString(hexString);

        // Convert the byte array to a binary string
        string binaryString = "";
        foreach (byte b in byteArray)
        {
            // Convert each byte to its binary representation and pad with leading zeros
            binaryString += Convert.ToString(b, 2).PadLeft(8, '0');
        }

        return binaryString;
    }
}