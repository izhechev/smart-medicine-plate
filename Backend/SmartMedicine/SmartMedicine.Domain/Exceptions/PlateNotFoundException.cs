using System.Net;

namespace SmartMedicine.Domain.Exceptions;

public class PlateNotFoundException() : SmartMedicineException("Plate not found.", HttpStatusCode.BadRequest);