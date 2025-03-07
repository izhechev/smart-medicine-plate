import { fetchData, fetchVoid } from "./baseApi";

export async function getPlateAlarms(
    plateId: number
): Promise<ApiResponse<Plate>> {
    return await fetchData<Plate>(`/api/plate/${plateId}/Alarms`, true, "GET");
}

export async function getPlateGroupAlarms(
    groupId: number
): Promise<ApiResponse<PlateGroup>> {
    return await fetchData<PlateGroup>(
        `/api/plateGroup/${groupId}/Alarms`,
        true,
        "GET"
    );
}

export async function getAllAlarms(): Promise<ApiResponse<PlateGroup[]>> {
    return await fetchData<PlateGroup[]>("/api/alarms", true, "GET");
}

export async function acknowledgeAlarm(
    id: number,
    acknowledged: boolean
): Promise<ApiResponse<void>> {
    return await fetchVoid(`/api/alarms/${id}/acknowledge`, true, "PUT", {
        acknowledged,
    });
}
