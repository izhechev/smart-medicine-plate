namespace SmartMedicine.API.Middlewares;

public class RequestLoggerMiddleware(RequestDelegate next)
{
    public async Task InvokeAsync(HttpContext context, ILogger<RequestLoggerMiddleware> logger)
    {
        logger.LogInformation($"Request: {context.Request.Method} {context.Request.Path}");
        await next(context);
        logger.LogInformation($"Response: {context.Response.StatusCode}");
    }
}