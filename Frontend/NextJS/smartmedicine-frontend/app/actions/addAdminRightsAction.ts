"use server";

import { redirect } from "next/navigation";
import { setUserRolesApi } from "../_lib/api/authApi";

export default async function addAdminRightsAction(formData: FormData) {
    const userId = formData.get("userId") as string;

    await setUserRolesApi(userId, ["Admin"]);

    redirect("/users");
}
