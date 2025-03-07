"use server";

import { redirect } from "next/navigation";
import { rejectUserAccessApi } from "../_lib/api/authApi";

export default async function rejectPendingAccessAction(formData: FormData) {
    const userId = formData.get("userId") as string;

    await rejectUserAccessApi(userId);

    redirect("/users");
}
