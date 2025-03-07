import { fetchData } from "./baseApi";

export async function getPlateDataFromPlate(
    plateId: number
): Promise<ApiResponse<PlateData[]>> {
    return await fetchData<PlateData[]>(`/api/plate/${plateId}/plateData`, true, "GET");
}