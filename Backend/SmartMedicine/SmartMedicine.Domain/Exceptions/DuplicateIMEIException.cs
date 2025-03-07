using System.Net;

namespace SmartMedicine.Domain.Exceptions;

public class DuplicateIMEIException() : SmartMedicineException("A plate with this IMEI already exists.", HttpStatusCode.BadRequest);