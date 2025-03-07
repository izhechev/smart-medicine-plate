import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { GroupThresholdComponent } from "@/app/_components/GroupThresholdComponent";
import { BinIcon } from "@/app/_components/icons/BinIcon";
import { EditIcon } from "@/app/_components/icons/EditIcon";
import { Modal } from "@/app/_components/modals/Modal";
import { AlarmTable } from "@/app/_components/tables/AlarmTable";
import { PlatesTable } from "@/app/_components/tables/PlatesTable";
import {
    deletePlateGroupApi,
    getPlateGroupApi,
} from "@/app/_lib/api/plateGroupApi";
import { notFound, redirect } from "next/navigation";

export default async function Page({ params }: { params: { id: number } }) {
    const deleteGroup = async () => {
        "use server";

        await deletePlateGroupApi(params.id);

        redirect("/plategroups");
    };

    const plateGroupResponse = await getPlateGroupApi(
        params.id,
        true,
        true,
        true
    );

    if (plateGroupResponse.success) {
        if (!plateGroupResponse.data) {
            return notFound();
        }

        const plateGroup: PlateGroup = plateGroupResponse.data!;

        return (
            <div className="m-auto w-full max-w-7xl mt-12">
                <div className="col-span-3">
                    <div className="flex justify-between items-end">
                        <div>
                            <h1 className="text-3xl font-bold">
                                {plateGroup.name}
                            </h1>
                            <p className="mt-1">{plateGroup.description}</p>
                        </div>
                        <div className="flex gap-2">
                            <a
                                href={`/plategroups/${plateGroup.id}/edit`}
                                className="btn btn-primary"
                            >
                                <EditIcon className="!opacity-100 !h-5 !w-5" />
                                Edit Group
                            </a>
                            {plateGroup.id !== 1 && (
                                <Modal
                                    id="deleteGroup"
                                    title="Delete Group"
                                    body={`Are you sure you want to delete the group "${plateGroup.name}"? This will move the plates assigned to this group to the default group.`}
                                    confirm={{
                                        action: deleteGroup,
                                        data: {
                                            groupId: plateGroup.id.toString(),
                                        },
                                        title: "Delete Group",
                                    }}
                                    button={
                                        <button className="btn btn-error">
                                            <BinIcon className="!opacity-100 !h-5 !w-5" />
                                            Delete Group
                                        </button>
                                    }
                                />
                            )}
                        </div>
                    </div>
                    <div className="flex justify-between mt-8">
                        <h2 className="text-xl font-bold">Thresholds</h2>
                        <a
                            className="btn btn-primary"
                            href={`/plategroups/${plateGroup.id}/thresholds`}
                        >
                            <EditIcon className="!opacity-100 !h-5 !w-5" />
                            <span className="ml-2">Edit thresholds</span>
                        </a>
                    </div>
                    <GroupThresholdComponent
                        groupThreshold={plateGroup.threshold}
                    />
                    <hr className="mt-10 mb-12 border-[1.5px]" />
                    <h2 className="text-xl font-bold mt-8">Alarms</h2>
                    {plateGroup.plates!.some(
                        (plate) => plate.alarms && plate.alarms.length > 0
                    ) ? (
                        <div className="overflow-y-scroll max-h-[24rem]">
                            <AlarmTable
                                plates={plateGroup.plates!}
                                plateName={true}
                                url={`/plategroups/${plateGroup.id}`}
                            />
                        </div>
                    ) : (
                        <p>There are no alarms for this group.</p>
                    )}
                    <hr className="mt-10 mb-12 border-[1.5px]" />
                    <h2 className="text-xl font-bold mt-8">Plates</h2>
                    {plateGroup.plates && (
                        <PlatesTable plates={plateGroup.plates} />
                    )}
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(plateGroupResponse.statusCode);
    }
}
