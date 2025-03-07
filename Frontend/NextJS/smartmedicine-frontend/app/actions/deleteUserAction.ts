"use server";

import { redirect } from "next/navigation";
import { deleteUserApi } from "../_lib/api/userApi";

export default async function deleteUserAction(formData: FormData): Promise<any> {
    const loginData = {
        userId: formData.get("userId") as string,
    };

    await deleteUserApi(loginData.userId);

    redirect("/users");
}
