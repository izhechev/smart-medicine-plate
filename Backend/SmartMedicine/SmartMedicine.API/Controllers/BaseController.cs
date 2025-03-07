using Microsoft.AspNetCore.Mvc;

namespace SmartMedicine.API.Controllers;

public class BaseController(ILogger<BaseController> logger) : ControllerBase
{
    protected readonly ILogger<BaseController> Logger = logger;
}