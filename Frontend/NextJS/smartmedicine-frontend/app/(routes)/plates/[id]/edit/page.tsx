import Form from "@/app/_components/Form";
import { HamburgerIcon } from "@/app/_components/icons/HamburgerIcon";
import { TagIcon } from "@/app/_components/icons/TagIcon";
import { getPlateApi, updatePlateApi } from "@/app/_lib/api/plateApi";
import { getPlateGroupsApi } from "@/app/_lib/api/plateGroupApi";
import { redirect } from "next/navigation";

export default async function Page({ params }: { params: { id: number } }) {
    const updatePlateAction = async (
        currentState: FormState,
        formData: FormData
    ) => {
        "use server";

        const plateData = {
            id: params.id,
            name: formData.get("name") as string,
            description: formData.get("description") as string,
            imei: formData.get("imei") as string,
            groupId: Number.parseInt(formData.get("groupId") as string),
        };

        if (!plateData.name) {
            return {
                errors: {
                    name: ["Name is required"],
                },
            };
        }

        if (!plateData.description) {
            return {
                errors: {
                    description: ["Description is required"],
                },
            };
        }

        // removed this because they told us to
        // if (!plateData.imei) {
        //     return {
        //         errors: {
        //             imei: ["IMEI is required"],
        //         },
        //     };
        // }

        const response = await updatePlateApi(
            plateData.id,
            plateData.name,
            plateData.description,
            plateData.imei,
            plateData.groupId
        );

        if (!response.success) {
            return {
                errors: response.errors,
            };
        }

        redirect("/plates/" + plateData.id);
    };

    const plate: ApiResponse<Plate> = await getPlateApi(params.id, true);
    const groups: ApiResponse<PlateGroup[]> = await getPlateGroupsApi();

    if (!plate || !plate.data || !groups || !groups.data) redirect("/plates");

    return (
        <div className="m-auto max-w-md">
            <div className="p-10 mt-24">
                <h1 className="text-2xl font-semibold mb-1">
                    Edit Plate: {plate.data.name}
                </h1>
                <p className="mb-4 text-sm text-gray-600">
                    Please fill out the form below to edit the plate details.
                </p>
                <Form
                    action={updatePlateAction}
                    submitButton={false}
                    className="grid gap-4"
                >
                    <label className="form-control" id="name">
                        <div className="label">
                            <span className="label-text">
                                Name <span className="text-red-500">*</span>
                            </span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <TagIcon />
                            <input
                                type="text"
                                className="grow"
                                placeholder="Name"
                                name="name"
                                autoComplete="off"
                                defaultValue={plate.data.name}
                                required
                            />
                        </label>
                    </label>
                    <label className="form-control" id="description">
                        <div className="label">
                            <span className="label-text">
                                Description{" "}
                                <span className="text-red-500">*</span>
                            </span>
                        </div>
                        <label className="textarea textarea-bordered flex items-center gap-2">
                            <HamburgerIcon />
                            <textarea
                                className="grow"
                                placeholder="Description"
                                name="description"
                                autoComplete="off"
                                defaultValue={plate.data.description}
                                required
                            />
                        </label>
                    </label>
                    {/* Removed this because they told us to */}
                    {/* <label className="form-control" id="imei">
                        <div className="label">
                            <span className="label-text">
                                IMEI Serial Number{" "}
                                <span className="text-red-500">*</span>
                            </span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <HashtagIcon />
                            <input
                                type="text"
                                placeholder="IMEI"
                                name="imei"
                                autoComplete="off"
                                defaultValue={plate.data.imei}
                                required
                            />
                        </label>
                    </label> */}
                    {/* Group select */}
                    <label className="form-control" id="groupId">
                        <div className="label">
                            <span className="label-text">
                                Group <span className="text-red-500">*</span>
                            </span>
                        </div>
                        <select
                            className="select select-bordered"
                            name="groupId"
                            defaultValue={plate.data.group?.id}
                            required
                        >
                            {groups.data.map((group) => (
                                <option key={group.id} value={group.id}>
                                    {group.name}
                                </option>
                            ))}
                        </select>
                    </label>
                    <div id="buttons" className="grid grid-cols-2 gap-4">
                        <a
                            className="btn btn-outline"
                            href={`/plates/${params.id}`}
                        >
                            Cancel
                        </a>
                        <button className="btn btn-primary" type="submit">
                            Save Changes
                        </button>
                    </div>
                </Form>
            </div>
        </div>
    );
}
