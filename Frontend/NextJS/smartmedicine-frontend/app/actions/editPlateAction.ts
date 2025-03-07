"use server";

import { redirect } from "next/navigation";
import { updatePlateApi } from "../_lib/api/plateApi";

export default async function editPlateAction(
    prevState: any,
    formData: FormData
): Promise<any> {
    const plateData = {
        id: formData.get("id") as number | null,
        name: formData.get("name") as string,
        description: formData.get("description") as string,
        imei: formData.get("imei") as string,
        groupId: formData.get("groupId") as number | null,
    };

    const response = await updatePlateApi(
        plateData.id!,
        plateData.name,
        plateData.description,
        plateData.imei,
        plateData.groupId
    );

    if (!response.success) {
        return {
            errors: response.errors,
        };
    }

    redirect(`/plates/${plateData.id}`);
}
