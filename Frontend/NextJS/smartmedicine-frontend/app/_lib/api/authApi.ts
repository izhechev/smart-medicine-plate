import { apiUrl } from "@/app/constants";
import { fetchData } from "./baseApi";

export interface AuthTokensResponse {
    accessToken: string;
    refreshToken: string;
}

export async function loginApi(
    userName: string,
    password: string
): Promise<ApiResponse<AuthTokensResponse>> {
    const response = await fetchData<AuthTokensResponse>(
        "/api/auth/login",
        false,
        "POST",
        {
            userName,
            password,
        }
    );
    return response;
}

export interface AuthenticateResponse {
    id: number;
    userName: string;
    fullName: string;
    profileImage: string;
    email: string;
    roles: string[];
}

export async function authenticateApi(
    accessToken: string,
    refreshToken?: string,
    isFromRefresh?: boolean
): Promise<AuthenticateResponse | undefined> {
    const response = await fetch(apiUrl + "/api/auth/authenticate", {
        method: "GET",
        headers: {
            "Content-Type": "application/json",
            Authorization: `Bearer ${accessToken}`,
        },
    });

    if (!response.ok) {
        if (response.status === 401 && refreshToken && !isFromRefresh) {
            const refreshResponse: AuthTokensResponse | undefined =
                await refreshApi(refreshToken);
            console.log("refreshing: ", refreshResponse);
            if (refreshResponse) {
                return authenticateApi(
                    refreshResponse.accessToken,
                    refreshResponse.refreshToken,
                    true
                );
            }
        }

        return undefined;
    }

    const json = await response.json();
    return json;
}

export async function refreshApi(
    refreshToken: string
): Promise<AuthTokensResponse | undefined> {
    const response = await fetch(apiUrl + "/api/auth/refresh", {
        method: "POST",
        headers: {
            "Content-Type": "application/json",
            Authorization: `Bearer ${refreshToken}`,
        },
    });

    if (!response.ok) {
        return undefined;
    }

    return await response.json();
}

export async function registerApi(
    userName: string,
    fullName: string,
    email: string,
    profileImage: string,
    password: string
): Promise<ApiResponse<CurrentUser>> {
    if (!userName || !password || !userName || !fullName || !email) {
        throw new Error("Missing credentials");
    }

    if (!profileImage || profileImage === "") {
        profileImage = "https://www.gravatar.com/avatar/" + userName;
    }

    const response = await fetch(apiUrl + "/api/auth/register", {
        method: "POST",
        headers: {
            "Content-Type": "application/json",
        },
        body: JSON.stringify({
            userName,
            fullName,
            email,
            profileImage,
            password,
        }),
    });

    if (!response.ok) {
        throw new Error("Invalid credentials");
    }

    return await response.json();
}

export async function setUserRolesApi(
    userId: string,
    roles: string[]
): Promise<ApiResponse<CurrentUser>> {
    const response = await fetchData<CurrentUser>(
        `/api/auth/roles/${userId}`,
        true,
        "PUT",
        { roles }
    );
    return response;
}

export async function acceptUserAccessApi(
    userId: string
): Promise<ApiResponse<CurrentUser>> {
    const response = await fetchData<CurrentUser>(
        `/api/auth/access/${userId}/accept`,
        true,
        "POST"
    );
    return response;
}

export async function rejectUserAccessApi(
    userId: string
): Promise<ApiResponse<null>> {
    const response = await fetchData<null>(
        `/api/auth/access/${userId}/reject`,
        true,
        "POST"
    );
    return response;
}

export async function changePasswordApi(
    currentPassword: string,
    newPassword: string
): Promise<ApiResponse<null>> {
    const response = await fetchData<null>(
        `/api/auth/changePassword`,
        true,
        "PUT",
        { 
            currentPassword,
            newPassword
        }
    );
    return response;
}