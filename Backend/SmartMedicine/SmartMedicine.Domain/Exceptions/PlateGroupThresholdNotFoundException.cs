using System.Net;

namespace SmartMedicine.Domain.Exceptions;

public class PlateGroupThresholdNotFoundException() : SmartMedicineException("Plate group threshold not found.", HttpStatusCode.BadRequest);