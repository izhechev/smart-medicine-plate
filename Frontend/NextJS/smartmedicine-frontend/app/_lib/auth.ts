import { cookies } from "next/headers";
import { cache } from "react";
import { accessTokenCookieName, refreshTokenCookieName } from "../constants";
import {
    AuthTokensResponse,
    AuthenticateResponse,
    authenticateApi,
    loginApi,
} from "./api/authApi";
import { fetchData } from "./api/baseApi";

export const useAuth = cache(() => {
    let user: CurrentUser;
    return {
        getUser: async () => {
            if (user) {
                return user;
            }

            const accessTokenCookie: string | undefined = cookies().get(
                accessTokenCookieName
            )?.value;

            if (accessTokenCookie) {
                const authenticateResponse: AuthenticateResponse | undefined =
                    await authenticateApi(accessTokenCookie);

                if (authenticateResponse) {
                    return authenticateResponse as CurrentUser;
                }
            }
            return undefined;
        },
    };
});

export async function login(username: string, password: string): Promise<ApiResponse<AuthTokensResponse>> {
    const tokens: ApiResponse<AuthTokensResponse> = await loginApi(
        username,
        password
    );

    if (tokens.success && tokens.data) {
        cookies().set(accessTokenCookieName, tokens.data.accessToken, {
            maxAge: 60 * 60 * 24 * 7,
        });
        cookies().set(refreshTokenCookieName, tokens.data.refreshToken, {
            maxAge: 60 * 60 * 24 * 7,
        });
    }

    return tokens;
}
export async function registerUser(
    userName: string,
    fullName: string,
    email: string,
    profileImage: string,
    password: string
): Promise<ApiResponse<CurrentUser>> {
    if (!userName || userName === "") {
        return {
            success: false,
            statusCode: 400,
            errors: {
                userName: ["Username is required"],
            },
        };
    }

    if (!fullName || fullName === "") {
        return {
            success: false,
            statusCode: 400,
            errors: {
                fullName: ["Full name is required"],
            },
        };
    }

    if (!email || email === "") {
        return {
            success: false,
            statusCode: 400,
            errors: {
                email: ["Email is required"],
            },
        };
    }

    if (!password || password === "") {
        return {
            success: false,
            statusCode: 400,
            errors: {
                password: ["Password is required"],
            },
        };
    }

    if (!profileImage || profileImage === "") {
        profileImage = "https://www.gravatar.com/avatar/" + userName;
    }

    return await fetchData<CurrentUser>("/api/auth/register", false, "POST", {
        userName,
        fullName,
        email,
        profileImage,
        password,
    });
}
