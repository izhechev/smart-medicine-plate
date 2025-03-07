using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Mvc;
using Microsoft.EntityFrameworkCore;
using SmartMedicine.API.Models.Response.User;
using SmartMedicine.Domain.Identity;
using SmartMedicine.Infrastructure.Database;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Authorize]
[Route("api/[controller]")]
public class UserController(ILogger<BaseController> logger) : BaseController(logger)
{
    [HttpGet]
    [ProducesResponseType<List<SimpleUserResponse>>(StatusCodes.Status200OK)]
    public async Task<Ok<List<SimpleUserResponse>>> GetUsers(SmartMedicineDbContext database, bool accessPending = false)
    {
        return TypedResults.Ok(await database.Users
            .Include(user => user.UserRoles)
            .ThenInclude(userRole => userRole.Role)
            .Where(user => user.AccessPending == accessPending)
            .Select(user => new SimpleUserResponse
            {
                Id = user.Id,
                UserName = user.UserName,
                FullName = user.FullName,
                ProfileImage = user.ProfileImage,
                Email = user.Email,
                Roles = user.UserRoles.Select(userRole => userRole.Role.Name)
            })
            .ToListAsync());
    }

    [HttpGet("{id:int}")]
    [ProducesResponseType<SimpleUserResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<SimpleUserResponse>, NotFound>> GetUser(SmartMedicineDbContext database, int id)
    {
        User? dbUser = await database.Users
            .Include(user => user.UserRoles)
            .ThenInclude(userRole => userRole.Role)
            .FirstOrDefaultAsync(u => u.Id == id);
        
        if (dbUser is null)
        {
            return TypedResults.NotFound();
        }
        
        return TypedResults.Ok(new SimpleUserResponse
        {
            Id = dbUser.Id,
            UserName = dbUser.UserName,
            FullName = dbUser.FullName,
            ProfileImage = dbUser.ProfileImage,
            Email = dbUser.Email,
            Roles = dbUser.UserRoles.Select(userRole => userRole.Role.Name)
        });
    }
    
    [HttpGet("username/{userName}")]
    [ProducesResponseType<SimpleUserResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<SimpleUserResponse>, NotFound>> GetUser(SmartMedicineDbContext database, string userName)
    {
        User? dbUser = await database.Users
            .Include(user => user.UserRoles)
            .ThenInclude(userRole => userRole.Role)
            .FirstOrDefaultAsync(u => u.UserName == userName);
        
        if (dbUser is null)
        {
            return TypedResults.NotFound();
        }
        
        return TypedResults.Ok(new SimpleUserResponse
        {
            Id = dbUser.Id,
            UserName = dbUser.UserName,
            FullName = dbUser.FullName,
            ProfileImage = dbUser.ProfileImage,
            Email = dbUser.Email,
            Roles = dbUser.UserRoles.Select(userRole => userRole.Role.Name)
        });
    }

    [HttpDelete("{id:int}")]
    [ProducesResponseType(StatusCodes.Status204NoContent)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<NoContent, NotFound>> DeleteUser(SmartMedicineDbContext database, int id)
    {
        User? dbUser = await database.Users.FirstOrDefaultAsync(u => u.Id == id);
        if (dbUser is null)
        {
            return TypedResults.NotFound();
        }

        database.Users.Remove(dbUser);
        await database.SaveChangesAsync();

        return TypedResults.NoContent();
    }
}