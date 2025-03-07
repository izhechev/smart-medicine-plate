import { fetchData } from "./baseApi";

export async function getPlateGroupThresholdsApi(groupId: number): Promise<ApiResponse<PlateGroupThreshold>> {
    return await fetchData<PlateGroupThreshold>(`/api/plateGroup/${groupId}/plateGroupThreshold`, true, "GET");
}

export async function updatePlateGroupThresholdsApi(groupId: number, thresholds: PlateGroupThreshold): Promise<ApiResponse<PlateGroup>> {
    return await fetchData<PlateGroup>(`/api/plateGroup/${groupId}/plateGroupThreshold`, true, "PUT", thresholds);
}
