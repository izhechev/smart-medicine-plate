import { AlarmTable } from "@/app/_components//tables/AlarmTable";
import { ChartComponent } from "@/app/_components/ChartComponent";
import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { GroupSidebarComponent } from "@/app/_components/GroupSidebarComponent";
import { LatestDataComponent } from "@/app/_components/LatestDataComponent";
import Tabs from "@/app/_components/Tabs";
import { BellIcon } from "@/app/_components/icons/BellIcon";
import { BellIconOutline } from "@/app/_components/icons/BellIconOutline";
import { EditIcon } from "@/app/_components/icons/EditIcon";
import { InfoIcon } from "@/app/_components/icons/InfoIcon";
import { BinIcon } from "@/app/_components/icons/BinIcon"; // Import the BinIcon
import { deletePlateApi, getPlateApi } from "@/app/_lib/api/plateApi";
import { getPlateDataFromPlate } from "@/app/_lib/api/plateDataApi";
import toggleIdentifyAction from "@/app/actions/toggleIdentifyAction";
import { notFound, redirect } from "next/navigation";
import Form from "@/app/_components/Form";

export default async function Page({ params }: { params: { id: number } }) {
    const deletePlateAction = async (
        currentState: FormState,
        formData: FormData
    ) => {
        "use server";

        await deletePlateApi(params.id)

        redirect("/plates");
    };

    const plateResponse = await getPlateApi(params.id, true, true, true);
    if (plateResponse.success) {
        if (!plateResponse.data) {
            return notFound();
        }

        const plate: Plate = plateResponse.data!;
        const plateData = await getPlateDataFromPlate(plate.id);

        return (
            <div className="m-auto w-full max-w-7xl mt-12">
                <div className="grid grid-cols-4 gap-6">
                    <div className="col-span-3">
                        <div className="flex justify-between items-end">
                            <div>
                                <h1 className="text-3xl font-bold">
                                    {plate.name}
                                </h1>
                                <p className="text-sm -mt-1 text-gray-600">
                                    IMEI: {plate.imei}
                                </p>
                                <p className="mt-1">{plate.description}</p>
                            </div>
                            <div className="grid grid-flow-col gap-4">
                                <form action={toggleIdentifyAction}>
                                    <input
                                        type="hidden"
                                        name="id"
                                        value={plate.id}
                                    />
                                    <input
                                        type="hidden"
                                        name="identify"
                                        value={
                                            plate.identify ? "false" : "true"
                                        }
                                    />
                                    <button className="btn" type="submit">
                                        {plate.identify ? (
                                            <div
                                                className="tooltip"
                                                data-tip="Identification enabled"
                                            >
                                                <BellIcon className="h-5 w-5 stroke-2" />
                                            </div>
                                        ) : (
                                            <div
                                                className="tooltip"
                                                data-tip="Identification disabled"
                                            >
                                                <BellIconOutline className="h-5 w-5 stroke-2" />
                                            </div>
                                        )}
                                    </button>
                                </form>
                                <a
                                    className="btn"
                                    href={`/plates/${plate.id}/edit`}
                                >
                                    <div
                                        className="tooltip"
                                        data-tip="Edit plate"
                                    >
                                        <EditIcon className="h-5 w-5 stroke-2" />
                                    </div>
                                </a>
                            <Form action={deletePlateAction} submitButton={false}>
                                <button id="delete-plate" className="btn" type="submit">
                                    <div
                                        className="tooltip"
                                        data-tip="Delete plate"
                                    >
                                        <BinIcon className="h-5 w-5 stroke-2" />
                                    </div>
                                </button>
                            </Form>
                            </div>
                            
                        </div>
                        <hr className="mt-2 mb-4 border-[1.5px]" />
                        <h2 className="text-xl font-bold flex">
                            <div>Latest Data</div>
                            <div className="dropdown">
                                <div
                                    tabIndex={0}
                                    role="button"
                                    className="btn btn-circle btn-ghost btn-xs text-info"
                                >
                                    <InfoIcon className="stroke-[2px] stroke-black" />
                                </div>
                                <div
                                    tabIndex={0}
                                    className="card compact dropdown-content z-[1] shadow bg-base-100 rounded-box w-64 border-2 border-gray-500"
                                >
                                    <div tabIndex={0} className="card-body">
                                        <h2 className="card-title">
                                            Color legend
                                        </h2>
                                        <div className="grid gap-2">
                                            <div className="flex items-center">
                                                <div className="w-4 h-4 rounded-full bg-gradient-to-br from-green-300 to-green-500"></div>
                                                <div className="ml-2">
                                                    Normal{" "}
                                                    <span className="font-normal">
                                                        (within threshold)
                                                    </span>
                                                </div>
                                            </div>
                                            <div className="flex items-center">
                                                <div className="w-4 h-4 rounded-full bg-gradient-to-br from-orange-300 to-orange-500"></div>
                                                <div className="ml-2">
                                                    Warning{" "}
                                                    <span className="font-normal">
                                                        (10% from threshold)
                                                    </span>
                                                </div>
                                            </div>
                                            <div className="flex items-center">
                                                <div className="w-4 h-4 rounded-full bg-gradient-to-br from-red-300 to-red-500"></div>
                                                <div className="ml-2">
                                                    Critical{" "}
                                                    <span className="font-normal">
                                                        (outside threshold)
                                                    </span>
                                                </div>
                                            </div>
                                        </div>
                                    </div>
                                </div>
                            </div>
                        </h2>
                        <LatestDataComponent
                            data={plate.data}
                            thresholds={plate.group?.threshold}
                        />

                        <hr className="mt-10 mb-12 border-[1.5px]" />
                        <h2 className="text-xl font-bold">Alarms</h2>
                        {plate.alarms && plate.alarms.length > 0 ? (
                            <div className="overflow-y-scroll max-h-[24rem]">
                                <AlarmTable
                                    plates={[plate]}
                                    plateName={false}
                                    url={`/plates/${plate.id}`}
                                />
                            </div>
                        ) : (
                            <p>There are no alarms for this plate.</p>
                        )}
                        <hr className="mt-10 mb-12 border-[1.5px]" />
                        <h2 className="text-xl font-bold">Historical Data</h2>
                        <div className="grid grid-cols-1 gap-4 my-4 mb-36">
                            {plateData.data && plateData.data.length > 0 ? (
                                <Tabs
                                    tabs={{
                                        temperature: {
                                            tab: "Temperature",
                                            content: (
                                                <ChartComponent
                                                    title="Temperature"
                                                    min={
                                                        plate.group?.threshold
                                                            ?.temperatureMin!
                                                    }
                                                    max={
                                                        plate.group?.threshold
                                                            ?.temperatureMax!
                                                    }
                                                    data={plateData.data!}
                                                    dataKey="temperature"
                                                />
                                            ),
                                        },
                                        humidity: {
                                            tab: "Humidity",
                                            content: (
                                                <ChartComponent
                                                    title="Humidity"
                                                    min={
                                                        plate.group?.threshold
                                                            ?.humidityMin!
                                                    }
                                                    max={
                                                        plate.group?.threshold
                                                            ?.humidityMax!
                                                    }
                                                    data={plateData.data!}
                                                    dataKey="humidity"
                                                />
                                            ),
                                        },
                                        battery: {
                                            tab: "Battery",
                                            content: (
                                                <ChartComponent
                                                    title="Battery"
                                                    min={
                                                        plate.group?.threshold
                                                            ?.batteryPercentageMin!
                                                    }
                                                    max={
                                                        plate.group?.threshold
                                                            ?.batteryPercentageMax!
                                                    }
                                                    data={plateData.data!}
                                                    dataKey="batteryPercentage"
                                                />
                                            ),
                                        },
                                        light: {
                                            tab: "Light",
                                            content: (
                                                <ChartComponent
                                                    title="Light"
                                                    min={
                                                        plate.group?.threshold
                                                            ?.lightMin!
                                                    }
                                                    max={
                                                        plate.group?.threshold
                                                            ?.lightMax!
                                                    }
                                                    data={plateData.data!}
                                                    dataKey="light"
                                                />
                                            ),
                                        },
                                        gForce: {
                                            tab: "Vibration",
                                            content: (
                                                <ChartComponent
                                                    title="Vibration"
                                                    min={
                                                        plate.group?.threshold
                                                            ?.gForceMin!
                                                    }
                                                    max={
                                                        plate.group?.threshold
                                                            ?.gForceMax!
                                                    }
                                                    data={plateData.data!}
                                                    dataKey="gForce"
                                                />
                                            ),
                                        },
                                    }}
                                />
                            ) : (
                                <div>
                                    No data available from the last 2 weeks.
                                </div>
                            )}
                        </div>
                    </div>
                    <div className="col-span-1 border-l-[2px] border-gray-200 p-4">
                        <GroupSidebarComponent group={plate.group} />
                    </div>
                    
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(plateResponse.statusCode);
    }
}
