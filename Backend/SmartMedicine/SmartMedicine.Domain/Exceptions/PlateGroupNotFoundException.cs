using System.Net;

namespace SmartMedicine.Domain.Exceptions;

public class PlateGroupNotFoundException() : SmartMedicineException("Plate group not found.", HttpStatusCode.BadRequest);