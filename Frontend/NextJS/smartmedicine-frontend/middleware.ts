import type { NextRequest } from "next/server";
import { NextResponse } from "next/server";
import { AuthenticateResponse, authenticateApi } from "./app/_lib/api/authApi";
import { accessTokenCookieName, refreshTokenCookieName } from "./app/constants";

const unprotectedRoutes = ["/login", "/register"];
const adminRoutes = ["/users"];

export async function middleware(
    request: NextRequest
): Promise<NextResponse | void> {
    if (request.nextUrl.pathname === "/logout") {
        return NextResponse.next();
    }

    if (!isLoggedIn(request)) {
        if (isProtectedRoute(request)) {
            return redirectToLogin(request);
        }
        return NextResponse.next();
    } else {
        const userAccessToken: string = getAccessToken(request)!;
        const userRefreshToken: string | undefined = getRefreshToken(request);

        const user: AuthenticateResponse | undefined = await authenticateApi(
            userAccessToken,
            userRefreshToken,
            false
        );

        if (!user) {
            return handleLogout(request);
        }

        if (isAdminRoute(request) && !isAdminUser(user)) {
            return redirectToHomePage(request);
        }

        if (isUnprotectedRoute(request)) {
            return redirectToHomePage(request);
        }

        return NextResponse.next();
    }
}

export const config = {
    matcher: ["/((?!api|_next/static|_next/image|.*\\.svg$|.*\\.png$).*)"],
};

function handleLogout(request: NextRequest): NextResponse {
    // Redirect to the login page without the accessToken cookie nor the refreshToken cookie
    const response = NextResponse.redirect(new URL("/login", request.url));
    response.cookies.set(accessTokenCookieName, "", {
        maxAge: 0,
    });
    response.cookies.set(refreshTokenCookieName, "", {
        maxAge: 0,
    });
    return response;
}

function redirectToLogin(request: NextRequest): NextResponse {
    return NextResponse.redirect(new URL("/login", request.url));
}

function redirectToHomePage(request: NextRequest): NextResponse {
    return NextResponse.redirect(new URL("/", request.url));
}

function getAccessToken(request: NextRequest): string | undefined {
    return request.cookies.get(accessTokenCookieName)?.value;
}

function getRefreshToken(request: NextRequest): string | undefined {
    return request.cookies.get(refreshTokenCookieName)?.value;
}

function isLoggedIn(request: NextRequest): boolean {
    return !!getAccessToken(request);
}

function isUnprotectedRoute(request: NextRequest): boolean {
    return unprotectedRoutes.some((route) =>
        request.nextUrl.pathname.startsWith(route)
    );
}

function isProtectedRoute(request: NextRequest): boolean {
    return !isUnprotectedRoute(request);
}

function isAdminRoute(request: NextRequest): boolean {
    return adminRoutes.some((route) =>
        request.nextUrl.pathname.startsWith(route)
    );
}

function isAdminUser(user: AuthenticateResponse | undefined): boolean {
    return user?.roles.includes("Admin") || false;
}
