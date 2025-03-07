import { accessTokenCookieName, apiUrl } from "@/app/constants";
import { cookies } from "next/headers";

export async function fetchData<T>(
    url: string,
    useAuth = true,
    method: "GET" | "POST" | "PUT" | "DELETE" = "GET",
    data?: any
): Promise<ApiResponse<T>> {
    const accessToken = cookies().get(accessTokenCookieName)?.value;
    const headers = {
        "Content-Type": "application/json",
        ...(useAuth && accessToken
            ? { Authorization: `Bearer ${accessToken}` }
            : {}),
    };
    const response = await fetch(apiUrl + url, {
        method: method,
        headers: headers,
        body: data ? JSON.stringify(data) : undefined,
    });

    if (response.ok) {
        return {
            success: true,
            statusCode: response.status,
            data: await response.json(),
        };
    } else {
        const res: ApiResponse<T> = {
            success: false,
            statusCode: response.status,
        };

        if (response.status === 400) {
            //if the response status is 400, it means there are validation errors and the backend should always return the errors in the response body
            res.errors = (await response.json()).errors;
        } else if (response.status === 401 || response.status === 403) {
            res.errors = {
                all: ["You are not authorized to perform this action."],
            };
        } else if (response.status === 404) {
            res.errors = {
                all: ["The requested resource was not found."],
            };
        } else {
            res.errors = {
                all: ["An unknown error occurred."],
            };
        }

        return res;
    }
}

export async function fetchVoid(
    url: string,
    useAuth = true,
    method: "GET" | "POST" | "PUT" | "DELETE" = "GET",
    data?: any
): Promise<ApiResponse<void>> {
    const accessToken = cookies().get(accessTokenCookieName)?.value;
    const headers = {
        "Content-Type": "application/json",
        ...(useAuth && accessToken
            ? { Authorization: `Bearer ${accessToken}` }
            : {}),
    };
    const response = await fetch(apiUrl + url, {
        method: method,
        headers: headers,
        body: data ? JSON.stringify(data) : undefined,
    });

    if (response.ok) {
        return {
            success: true,
            statusCode: response.status,
        };
    } else {
        const res: ApiResponse<void> = {
            success: false,
            statusCode: response.status,
        };

        if (response.status === 400) {
            //if the response status is 400, it means there are validation errors and the backend should always return the errors in the response body
            res.errors = (await response.json()).errors;
        } else if (response.status === 401 || response.status === 403) {
            res.errors = {
                all: ["You are not authorized to perform this action."],
            };
        } else if (response.status === 404) {
            res.errors = {
                all: ["The requested resource was not found."],
            };
        } else {
            res.errors = {
                all: ["An unknown error occurred."],
            };
        }

        return res;
    }
}
