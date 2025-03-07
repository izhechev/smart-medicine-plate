import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { PlusIcon } from "@/app/_components/icons/PlusIcon";
import { PlateGroupsTable } from "@/app/_components/tables/PlateGroupsTable";
import { getPlateGroupsApi } from "@/app/_lib/api/plateGroupApi";

export default async function Page() {
    const plateGroupsResponse: ApiResponse<PlateGroup[]> =
        await getPlateGroupsApi();
    if (plateGroupsResponse.success) {
        if (!plateGroupsResponse.data) {
            return <div>No plate groups found.</div>;
        }

        const plateGroups: PlateGroup[] = plateGroupsResponse.data!;

        return (
            <div className="m-auto w-full max-w-7xl mt-12">
                <div className="flex justify-between">
                    <div>
                        <h1 className="text-2xl font-bold mb-1">
                            Plate Groups
                        </h1>
                        <p className="mb-4 text-sm text-gray-600 max-w-3xl">
                            Plate groups are used to group plates together. They
                            are primarily used to apply thresholds to multiple
                            plates at once.
                        </p>
                    </div>
                    <a href="/plategroups/new" className="btn btn-primary">
                        <PlusIcon className="!opacity-100 !h-5 !w-5" />
                        Add Group
                    </a>
                </div>
                <div className="overflow-x-auto">
                    <PlateGroupsTable plateGroups={plateGroups} />
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(plateGroupsResponse.statusCode);
    }
}
