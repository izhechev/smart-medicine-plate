import { fetchData, fetchVoid } from "./baseApi";

export async function getUsersApi(
    accessPending: boolean
): Promise<ApiResponse<User[]>> {
    return await fetchData<User[]>(`/api/user?accessPending=${accessPending}`, true, "GET");
}

export async function deleteUserApi(userId: string): Promise<void> {
    await fetchVoid(`/api/user/${userId}`, true, "DELETE");
}
