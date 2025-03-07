using System.Net;

namespace SmartMedicine.Domain.Exceptions;

public class SmartMedicineException(string message, HttpStatusCode statusCode) : Exception(message)
{
    public int StatusCode { get; set; } = (int) statusCode;
}