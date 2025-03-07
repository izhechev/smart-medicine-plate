import { AlarmTable } from "@/app/_components/tables/AlarmTable";
import { getAllAlarms } from "@/app/_lib/api/plateAlarmApi";

export default async function Page() {
    const groups: ApiResponse<PlateGroup[]> = await getAllAlarms();
     
    return (
        <div className="m-auto w-full max-w-7xl p-4">
            <h1 className="text-2xl font-bold mb-4">Last Alarms</h1>
            <AlarmTable plates={groups.data?.map((group) => group.plates).flat() as Plate[]} plateName={true} url="/alarms" />
        </div>
    );
}