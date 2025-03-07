using SmartMedicine.Domain.Exceptions;

namespace SmartMedicine.API.Middlewares;

public class ExceptionMiddleware(RequestDelegate next)
{
    public async Task InvokeAsync(HttpContext context, ILogger<ExceptionMiddleware> logger)
    {
        try
        {
            await next(context);
        } catch (SmartMedicineException ex)
        {
            context.Response.StatusCode = ex.StatusCode;
            await context.Response.WriteAsJsonAsync(new
            {
                Error = ex.Message
            });
        }
    }
}