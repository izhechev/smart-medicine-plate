"use server";

import { redirect } from "next/navigation";
import { acceptUserAccessApi } from "../_lib/api/authApi";

export default async function acceptPendingAccessAction(formData: FormData) {
    "use server";

    const userId = formData.get("userId") as string;

    await acceptUserAccessApi(userId);

    redirect("/users");
}
