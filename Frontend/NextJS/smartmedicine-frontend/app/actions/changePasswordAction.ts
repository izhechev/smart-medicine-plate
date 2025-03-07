"use server";

import { RedirectType, redirect } from "next/navigation";
import { changePasswordApi } from "../_lib/api/authApi";

export default async function changePasswordAction(
    currentState: FormState,
    formData: FormData
): Promise<any> {
    const currentPassword = formData.get("currentPassword") as string;
    const newPassword = formData.get("newPassword") as string;
    const confirmPassword = formData.get("confirmPassword") as string;

    if (newPassword !== confirmPassword) {
        return {
            errors: {
                confirmPassword: ["Passwords do not match"],
            },
        };
    }

    const response = await changePasswordApi(currentPassword, newPassword);

    if (!response.success) {
        return {
            errors: response.errors,
        };
    }

    redirect("/");
}
