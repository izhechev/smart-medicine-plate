//Define the auth token cookie name. The auth token cookie is used to store the user's authentication token
export const accessTokenCookieName = "accessToken";
//Define the refresh token cookie name. The refresh token cookie is used to store the user's refresh token
export const refreshTokenCookieName = "refreshToken";
//Define the api URL
export const apiUrl = process.env.NODE_ENV === "production"
    ? "http://smartmedicine-backend"
    : "http://localhost:5000";
//Define the admin role name
export const adminRole = "Admin";
