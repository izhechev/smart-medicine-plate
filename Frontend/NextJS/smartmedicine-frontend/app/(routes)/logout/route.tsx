import { accessTokenCookieName, refreshTokenCookieName } from "@/app/constants";
import { NextRequest, NextResponse } from "next/server";

export async function GET(request: NextRequest): Promise<NextResponse> {
    const response = NextResponse.redirect(new URL("/login", request.url));
    response.cookies.set(accessTokenCookieName, "", {
        maxAge: 0,
    });
    response.cookies.set(refreshTokenCookieName, "", {
        maxAge: 0,
    });
    return response;
}
