"use server";

import { redirect } from "next/navigation";
import { updatePlateIdentifyApi } from "../_lib/api/plateApi";

export default async function toggleIdentifyAction(formData: FormData) {
    const id = formData.get("id") as number | null;
    const identify = formData.get("identify") as string | null;

    if (id && identify) {
        await updatePlateIdentifyApi(id, identify === "true");
        redirect(`/plates/${id}`);
    }

    redirect(`/plates`);
}
