using System.ComponentModel.DataAnnotations;
using System.Diagnostics;
using System.Security.Claims;
using Microsoft.AspNetCore.Authentication;
using Microsoft.AspNetCore.Authentication.BearerToken;
using Microsoft.AspNetCore.Authorization;
using Microsoft.AspNetCore.Http.HttpResults;
using Microsoft.AspNetCore.Identity;
using Microsoft.AspNetCore.Mvc;
using Microsoft.EntityFrameworkCore;
using Microsoft.Extensions.Options;
using SmartMedicine.API.Models.Request.Auth;
using SmartMedicine.API.Models.Response;
using SmartMedicine.API.Models.Response.User;
using SmartMedicine.Domain.Identity;
using SmartMedicine.Infrastructure.Database;
using RegisterRequest = SmartMedicine.API.Models.Request.Auth.RegisterRequest;
using LoginRequest = SmartMedicine.API.Models.Request.Auth.LoginRequest;
using RefreshRequest = SmartMedicine.API.Models.Request.Auth.RefreshRequest;
using SignInResult = Microsoft.AspNetCore.Identity.SignInResult;

namespace SmartMedicine.API.Controllers;

[ApiController]
[Route("api/[controller]")]
public class AuthController(ILogger<BaseController> logger) : BaseController(logger)
{
    private static readonly EmailAddressAttribute EmailAddressAttribute = new();
    
    [HttpGet("authenticate")]
    [Authorize]
    [ProducesResponseType<SimpleUserResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    public async Task<Results<Ok<SimpleUserResponse>, UnauthorizedHttpResult>> Authenticate(SmartMedicineDbContext database)
    {
        int userId = int.Parse(HttpContext.User.FindFirstValue(ClaimTypes.NameIdentifier) ?? "0");
        User? user = await database.Users
            .Include(u => u.UserRoles)
            .ThenInclude(ur => ur.Role)
            .Where(u => u.Id == userId).FirstOrDefaultAsync();
            
        if (user is null)
        {
            return TypedResults.Unauthorized();
        }
            
        SimpleUserResponse simpleUserResponse = new()
        {
            Id = user.Id,
            UserName = user.UserName,
            FullName = user.FullName,
            ProfileImage= user.ProfileImage,
            Email = user.Email,
            Roles = user.UserRoles.Select(ur => ur.Role.Name),
            AlarmCount = await database.PlateAlarms.CountAsync(a => a.Acknowledged == false)
        };
            
        return TypedResults.Ok(simpleUserResponse);
    }

    [HttpPost("register")]
    [ProducesResponseType<SimpleUserResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<SuccessResponse<SimpleUserResponse>>, ValidationProblem>> Register(RegisterRequest registerRequest,
        UserManager<User> userManager, IUserStore<User> userStore)
    {
        if (!userManager.SupportsUserEmail)
        {
            throw new NotSupportedException(
                $"{nameof(AuthController)} requires a user store with email support.");
        }

        IUserEmailStore<User> emailStore = (IUserEmailStore<User>)userStore;
        string email = registerRequest.Email;

        if (string.IsNullOrEmpty(email) || !EmailAddressAttribute.IsValid(email))
        {
            return CreateValidationProblem(IdentityResult.Failed(userManager.ErrorDescriber.InvalidEmail(email)));
        }

        string username = registerRequest.UserName;

        if (string.IsNullOrEmpty(username) || username.Length < 3 || username.Length > 24)
        {
            return CreateValidationProblem(IdentityResult.Failed(GetUsernameErrors(username)));
        }

        User user = new()
        {
            UserName = registerRequest.UserName,
            FullName = registerRequest.FullName,
            ProfileImage = registerRequest.ProfileImage,
            AccessPending = true
        };
        await userStore.SetUserNameAsync(user, registerRequest.UserName, CancellationToken.None);
        await emailStore.SetEmailAsync(user, email, CancellationToken.None);
        IdentityResult result = await userManager.CreateAsync(user, registerRequest.Password);

        if (!result.Succeeded)
        {
            return CreateValidationProblem(result);
        }

        return TypedResults.Ok(new SuccessResponse<SimpleUserResponse>
        {
            Success = true,
            Message = "User registered successfully.",
            Data = new SimpleUserResponse
            {
                Id = user.Id,
                UserName = user.UserName,
                FullName = user.FullName,
                ProfileImage = user.ProfileImage,
                Email = user.Email!,
                Roles = await userManager.GetRolesAsync(user)
            }
        });
    }
    
    [HttpPost("login")]
    [ProducesResponseType<AccessTokenResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    public async Task<Results<Ok<AccessTokenResponse>, EmptyHttpResult, ValidationProblem>> Login(LoginRequest loginRequest, SignInManager<User> signInManager, UserManager<User> userManager)
    {
        signInManager.AuthenticationScheme = IdentityConstants.BearerScheme;
        
        User? user = await userManager.FindByNameAsync(loginRequest.UserName);
        
        if (user is null)
        {
            return TypedResults.ValidationProblem(new Dictionary<string, string[]>
            {
                ["all"] = ["Username or password incorrect."]
            });
        }

        if (user.AccessPending)
        {
            return TypedResults.ValidationProblem(new Dictionary<string, string[]>
            {
                ["all"] = ["Your account has not been approved yet."]
            });
        }
        
        SignInResult result = await signInManager.PasswordSignInAsync(loginRequest.UserName, loginRequest.Password, true, lockoutOnFailure: true);

        if (!result.Succeeded)
        {
            return TypedResults.ValidationProblem(new Dictionary<string, string[]>
            {
                ["all"] = ["Username or password incorrect."]
            });
        }
        
        // The signInManager already produced the needed response in the form of a cookie or bearer token.
        return TypedResults.Empty;
    }
    
    [HttpPost("logout")]
    [ProducesResponseType(StatusCodes.Status204NoContent)]
    public async Task<NoContent> Logout(SignInManager<User> signInManager)
    {
        await signInManager.SignOutAsync();
        return TypedResults.NoContent();
    }
    
    [HttpPost("refresh")]
    [ProducesResponseType<AccessTokenResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    public async Task<Results<Ok<AccessTokenResponse>, UnauthorizedHttpResult, SignInHttpResult, ChallengeHttpResult>> 
        Refresh(RefreshRequest refreshRequest, SignInManager<User> signInManager, IOptionsMonitor<BearerTokenOptions> bearerTokenOptions, TimeProvider timeProvider)
    {
        ISecureDataFormat<AuthenticationTicket> refreshTokenProtector = bearerTokenOptions.Get(IdentityConstants.BearerScheme).RefreshTokenProtector;
        AuthenticationTicket? refreshTicket = refreshTokenProtector.Unprotect(refreshRequest.RefreshToken);

        // Reject the /refresh attempt with a 401 if the token expired or the security stamp validation fails
        if (refreshTicket?.Properties.ExpiresUtc is not { } expiresUtc ||
            timeProvider.GetUtcNow() >= expiresUtc ||
            await signInManager.ValidateSecurityStampAsync(refreshTicket.Principal) is not { } user)
        {
            return TypedResults.Challenge();
        }

        ClaimsPrincipal newPrincipal = await signInManager.CreateUserPrincipalAsync(user);
        return TypedResults.SignIn(newPrincipal, authenticationScheme: IdentityConstants.BearerScheme);
    }

    [HttpPut("changePassword")]
    [Authorize]
    [ProducesResponseType<AccessTokenResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<IdentityResult>, UnauthorizedHttpResult, BadRequest<IdentityResult>, ValidationProblem>>
        ChangePassword(ChangePasswordRequest changePasswordRequest, UserManager<User> userManager)
    {
        string id = HttpContext.User.FindFirstValue(ClaimTypes.NameIdentifier) ?? "0";
        User? user = await userManager.FindByIdAsync(id);

        if (user is null)
        {
            return TypedResults.Unauthorized();
        }
        
        string token = await userManager.GeneratePasswordResetTokenAsync(user);
        
        if (!await userManager.CheckPasswordAsync(user, changePasswordRequest.CurrentPassword)) {
            return TypedResults.ValidationProblem(new Dictionary<string, string[]>
            {
                [nameof(changePasswordRequest.CurrentPassword)] = ["Current password is incorrect."]
            });
        }
        
        IdentityResult result = await userManager.ResetPasswordAsync(user, token, changePasswordRequest.NewPassword);
        
        if (!result.Succeeded) return TypedResults.ValidationProblem(
            new Dictionary<string, string[]>
            {
                [nameof(changePasswordRequest.NewPassword)] = result.Errors.Select(error => error.Description).ToArray()
            });
        
        return TypedResults.Ok(result);
    }

    [HttpPut("roles/{id}")]
    [Authorize]
    [ProducesResponseType<AccessTokenResponse>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    [ProducesResponseType<ValidationProblem>(StatusCodes.Status400BadRequest)]
    public async Task<Results<Ok<IdentityResult>, UnauthorizedHttpResult, BadRequest<string>, BadRequest<IdentityResult>>>
        EditRoles(int id, EditRolesRequest editRolesRequest, UserManager<User> userManager)
    {
        string currentUserId = HttpContext.User.FindFirstValue(ClaimTypes.NameIdentifier) ?? "0";

        if (id.ToString() == currentUserId) return TypedResults.BadRequest("You cannot change your own roles.");
        
        User? currentUser = await userManager.FindByIdAsync(currentUserId);

        if (currentUser is null)
        {
            return TypedResults.Unauthorized();
        }
        
        IList<string> currentUserRoles = await userManager.GetRolesAsync(currentUser);

        if (!currentUserRoles.Contains("Admin")) return TypedResults.Unauthorized();
        
        User? user = await userManager.FindByIdAsync(id.ToString());
        
        if (user is null)
        {
            return TypedResults.BadRequest("No user found.");
        }
        
        IList<string> userRoles = await userManager.GetRolesAsync(user);

        IdentityResult result;
        IdentityResult result1 = await userManager.RemoveFromRolesAsync(user, userRoles.Except(editRolesRequest.Roles));
        IdentityResult result2 = await userManager.AddToRolesAsync(user, editRolesRequest.Roles.Except(userRoles));
        
        if (result1.Succeeded && result2.Succeeded)
        {
            result = IdentityResult.Success;
        }
        else
        {
            result = IdentityResult.Failed(result1.Errors.Concat(result2.Errors).ToArray());
        }
        
        if (!result.Succeeded) return TypedResults.BadRequest(result);
        
        return TypedResults.Ok(result);
    }
    
    private static IdentityError[] GetUsernameErrors(string username)
    {
        IdentityError[] errors = new IdentityError[1];
        
        if (string.IsNullOrEmpty(username))
        {
            errors[0] = new IdentityError
            {
                Code = "UserName",
                Description = "User name cannot be empty."
            };
        }
        else
            errors[0] = username.Length switch
            {
                < 3 => new IdentityError
                {
                    Code = "UserName", Description = "User name cannot be shorter than 3 characters."
                },
                > 24 => new IdentityError
                {
                    Code = "UserName", Description = "User name cannot be longer than 24 characters."
                },
                _ => errors[0]
            };

        return errors;
    }
    
    [HttpPost("access/{id}/accept")]
    [Authorize]
    [ProducesResponseType<SuccessResponse<SimpleUserResponse>>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<SuccessResponse<SimpleUserResponse>>, UnauthorizedHttpResult, NotFound, BadRequest<IdentityResult>>> AcceptAccessRequest(int id, UserManager<User> userManager)
    {
        string currentUserId = HttpContext.User.FindFirstValue(ClaimTypes.NameIdentifier) ?? "0";
        User? currentUser = await userManager.FindByIdAsync(currentUserId);

        if (currentUser is null)
        {
            return TypedResults.Unauthorized();
        }
        
        IList<string> currentUserRoles = await userManager.GetRolesAsync(currentUser);

        if (!currentUserRoles.Contains("Admin")) return TypedResults.Unauthorized();
        
        User? user = await userManager.FindByIdAsync(id.ToString());
        
        if (user is null)
        {
            return TypedResults.NotFound();
        }
        
        user.AccessPending = false;
        IdentityResult result = await userManager.UpdateAsync(user);
        
        if (!result.Succeeded) return TypedResults.BadRequest(result);
        
        return TypedResults.Ok(new SuccessResponse<SimpleUserResponse>
        {
            Success = true,
            Message = "Access request accepted.",
            Data = new SimpleUserResponse
            {
                Id = user.Id,
                UserName = user.UserName,
                FullName = user.FullName,
                ProfileImage = user.ProfileImage,
                Email = user.Email!,
                Roles = await userManager.GetRolesAsync(user)
            }
        });
    }
    
    [HttpPost("access/{id}/reject")]
    [Authorize]
    [ProducesResponseType<SuccessResponse<SimpleUserResponse>>(StatusCodes.Status200OK)]
    [ProducesResponseType(StatusCodes.Status401Unauthorized)]
    [ProducesResponseType(StatusCodes.Status404NotFound)]
    public async Task<Results<Ok<SuccessResponse<SimpleUserResponse>>, UnauthorizedHttpResult, NotFound, BadRequest<IdentityResult>>> RejectAccessRequest(int id, UserManager<User> userManager)
    {
        string currentUserId = HttpContext.User.FindFirstValue(ClaimTypes.NameIdentifier) ?? "0";
        User? currentUser = await userManager.FindByIdAsync(currentUserId);

        if (currentUser is null)
        {
            return TypedResults.Unauthorized();
        }
        
        IList<string> currentUserRoles = await userManager.GetRolesAsync(currentUser);

        if (!currentUserRoles.Contains("Admin")) return TypedResults.Unauthorized();
        
        User? user = await userManager.FindByIdAsync(id.ToString());
        
        if (user is null)
        {
            return TypedResults.NotFound();
        }
        
        IdentityResult result = await userManager.DeleteAsync(user);
        
        if (!result.Succeeded) return TypedResults.BadRequest(result);
        
        return TypedResults.Ok(new SuccessResponse<SimpleUserResponse>
        {
            Success = true,
            Message = "Access request rejected. User deleted."
        });
    }

    private static ValidationProblem CreateValidationProblem(IdentityResult result)
    {
        // We expect a single error code and description in the normal case.
        // This could be golfed with GroupBy and ToDictionary, but perf! :P
        Debug.Assert(!result.Succeeded);
        Dictionary<string, string[]> errorDictionary = new(1);

        foreach (IdentityError error in result.Errors)
        {
            string[] newDescriptions;

            if (errorDictionary.TryGetValue(error.Code, out string[]? descriptions))
            {
                newDescriptions = new string[descriptions.Length + 1];
                Array.Copy(descriptions, newDescriptions, descriptions.Length);
                newDescriptions[descriptions.Length] = error.Description;
            }
            else
            {
                newDescriptions = [error.Description];
            }

            errorDictionary[error.Code] = newDescriptions;
        }

        return TypedResults.ValidationProblem(errorDictionary);
    }
}