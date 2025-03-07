import { fetchData, fetchVoid } from "./baseApi";

export async function getPlateGroupsApi(): Promise<ApiResponse<PlateGroup[]>> {
    return await fetchData<PlateGroup[]>("/api/plateGroup", true, "GET");
}

export async function getPlateGroupApi(id: number, thresholds: boolean = false, plates: boolean = false, alarms: boolean = false): Promise<ApiResponse<PlateGroup>> {
    return await fetchData<PlateGroup>(`/api/plateGroup/${id}?thresholds=${thresholds}&plates=${plates}&alarms=${alarms}`, true, "GET");
}

export async function createPlateGroupApi(name: string, description: string): Promise<ApiResponse<PlateGroup>> {
    return await fetchData<PlateGroup>("/api/plateGroup", true, "POST", {
        name,
        description,
    });
}

export async function updatePlateGroupApi(id: number, name: string, description: string): Promise<ApiResponse<PlateGroup>> {
    return await fetchData<PlateGroup>(`/api/plateGroup/${id}`, true, "PUT", {
        name,
        description,
    });
}

export async function deletePlateGroupApi(id: number): Promise<ApiResponse<void>> {
    return await fetchVoid(`/api/plateGroup/${id}`, true, "DELETE");
}