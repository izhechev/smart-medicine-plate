import { fetchData, fetchVoid } from "./baseApi";

export async function getPlatesApi(): Promise<ApiResponse<Plate[]>> {
    return await fetchData<Plate[]>("/api/plate", true, "GET");
}

export async function getPlateApi(
    id: number,
    group: boolean = false,
    latestData: boolean = false,
    alarms: boolean = false
): Promise<ApiResponse<Plate>> {
    const response = await fetchData<Plate>(
        `/api/plate/${id}?group=${group}&latestData=${latestData}&alarms=${alarms}`,
        true,
        "GET"
    );
    return response;
}

export async function deletePlateApi(
    id: number
): Promise<ApiResponse<void>> {
    const response = await fetchVoid(
        `/api/plate/${id}`,
        true,
        "DELETE"
    );
    return response;
}
export async function updatePlateApi(
    id: number,
    name: string,
    description: string,
    imei: string,
    groupId: number | null = null
): Promise<ApiResponse<Plate>> {
    const response = await fetchData<Plate>(`/api/plate/${id}`, true, "PUT", {
        name,
        description,
        imei,
        groupId,
    });
    return response;
}

export async function updatePlateIdentifyApi(
    id: number,
    identify: boolean
): Promise<ApiResponse<Plate>> {
    const response = await fetchData<Plate>(`/api/plate/${id}`, true, "PUT", {
        identify,
    });
    return response;
}
