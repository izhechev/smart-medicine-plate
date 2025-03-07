import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { MaxIcon } from "@/app/_components/icons/MaxIcon";
import { MinIcon } from "@/app/_components/icons/MinIcon";
import {
    getPlateGroupThresholdsApi,
    updatePlateGroupThresholdsApi,
} from "@/app/_lib/api/plateGroupThresholdsApi";
import { notFound, redirect } from "next/navigation";

export default async function Page({ params }: { params: { id: number } }) {
    async function submitForm(formData: FormData) {
        "use server";

        const registerData: PlateGroupThreshold = {
            temperatureMin: Number.parseFloat(
                formData.get("temperatureMin") as string
            ),
            temperatureMax: Number.parseFloat(
                formData.get("temperatureMax") as string
            ),
            humidityMin: Number.parseFloat(
                formData.get("humidityMin") as string
            ),
            humidityMax: Number.parseFloat(
                formData.get("humidityMax") as string
            ),
            lightMin: Number.parseFloat(formData.get("lightMin") as string),
            lightMax: Number.parseFloat(formData.get("lightMax") as string),
            gForceMin: Number.parseFloat(formData.get("gForceMin") as string),
            gForceMax: Number.parseFloat(formData.get("gForceMax") as string),
            batteryPercentageMin: Number.parseFloat(
                formData.get("batteryPercentageMin") as string
            ),
            batteryPercentageMax: Number.parseFloat(
                formData.get("batteryPercentageMax") as string
            ),
        };

        await updatePlateGroupThresholdsApi(params.id, registerData);

        redirect(`/plategroups/${params.id}`);
    }

    const plateGroupThresholdResponse = await getPlateGroupThresholdsApi(
        params.id
    );

    console.log(plateGroupThresholdResponse);

    if (plateGroupThresholdResponse.success) {
        if (!plateGroupThresholdResponse.data) {
            return notFound();
        }

        const threshold: PlateGroupThreshold =
            plateGroupThresholdResponse.data!;

        return (
            <div className="m-auto max-w-md">
                <div className="p-10 mt-24">
                    <h1 className="text-2xl font-semibold mb-1">
                        Edit Thresholds
                    </h1>
                    <p className="mb-4 text-sm text-gray-600">
                        Please fill in this form to update the thresholds for
                        this plate group.
                    </p>
                    <form
                        action={submitForm}
                        className="grid gap-2"
                        autoComplete="off"
                    >
                        <div>
                            <div className="label label-text">Temperature</div>
                            <div className="flex gap-4">
                                <label className="input input-bordered flex items-center gap-2">
                                    <MinIcon />
                                    <input
                                        type="number"
                                        min="-20"
                                        max="80"
                                        className="grow min-w-36"
                                        placeholder="Min Temperature"
                                        name="temperatureMin"
                                        autoComplete="off"
                                        defaultValue={threshold.temperatureMin}
                                    />
                                </label>
                                <label className="input input-bordered flex items-center gap-2">
                                    <MaxIcon />
                                    <input
                                        type="number"
                                        min="-20"
                                        max="80"
                                        className="grow min-w-36"
                                        placeholder="Max Temperature"
                                        name="temperatureMax"
                                        autoComplete="off"
                                        defaultValue={threshold.temperatureMax}
                                    />
                                </label>
                            </div>
                        </div>
                        <div>
                            <div className="label label-text">Humidity</div>
                            <div className="flex gap-4">
                                <label className="input input-bordered flex items-center gap-2">
                                    <MinIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Min Humidity"
                                        name="humidityMin"
                                        autoComplete="off"
                                        defaultValue={threshold.humidityMin}
                                    />
                                </label>
                                <label className="input input-bordered flex items-center gap-2">
                                    <MaxIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Max Humidity"
                                        name="humidityMax"
                                        autoComplete="off"
                                        defaultValue={threshold.humidityMax}
                                    />
                                </label>
                            </div>
                        </div>
                        <div>
                            <div className="label label-text">UV</div>
                            <div className="flex gap-4">
                                <label className="input input-bordered flex items-center gap-2">
                                    <MinIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Min Uv"
                                        name="lightMin"
                                        autoComplete="off"
                                        defaultValue={threshold.lightMin}
                                    />
                                </label>
                                <label className="input input-bordered flex items-center gap-2">
                                    <MaxIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Max UV"
                                        name="lightMax"
                                        autoComplete="off"
                                        defaultValue={threshold.lightMax}
                                    />
                                </label>
                            </div>
                        </div>
                        <div>
                            <div className="label label-text">Vibration</div>
                            <div className="flex gap-4">
                                <label className="input input-bordered flex items-center gap-2">
                                    <MinIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Min Vibration"
                                        name="gForceMin"
                                        autoComplete="off"
                                        defaultValue={threshold.gForceMin}
                                    />
                                </label>
                                <label className="input input-bordered flex items-center gap-2">
                                    <MaxIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Max Vibration"
                                        name="gForceMax"
                                        autoComplete="off"
                                        defaultValue={threshold.gForceMax}
                                    />
                                </label>
                            </div>
                        </div>
                        <div>
                            <div className="label label-text">Battery</div>
                            <div className="flex gap-4">
                                <label className="input input-bordered flex items-center gap-2">
                                    <MinIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Min Battery"
                                        name="batteryPercentageMin"
                                        autoComplete="off"
                                        defaultValue={
                                            threshold.batteryPercentageMin
                                        }
                                    />
                                </label>
                                <label className="input input-bordered flex items-center gap-2">
                                    <MaxIcon />
                                    <input
                                        type="number"
                                        min="0"
                                        max="100"
                                        className="grow min-w-36"
                                        placeholder="Max Battery"
                                        name="batteryPercentageMax"
                                        autoComplete="off"
                                        defaultValue={
                                            threshold.batteryPercentageMax
                                        }
                                    />
                                </label>
                            </div>
                        </div>

                        <div
                            id="buttons"
                            className="grid grid-cols-2 gap-4 mt-4"
                        >
                            <a
                                className="btn btn-outline"
                                href={`/plategroups/${params.id}`}
                            >
                                Cancel
                            </a>
                            <button className="btn btn-primary" type="submit">
                                Save Changes
                            </button>
                        </div>
                    </form>
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(plateGroupThresholdResponse.statusCode);
    }
}
