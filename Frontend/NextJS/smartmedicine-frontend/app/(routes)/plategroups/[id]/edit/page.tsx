import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import Form from "@/app/_components/Form";
import { HamburgerIcon } from "@/app/_components/icons/HamburgerIcon";
import { TagIcon } from "@/app/_components/icons/TagIcon";
import {
    getPlateGroupApi,
    updatePlateGroupApi,
} from "@/app/_lib/api/plateGroupApi";
import { notFound, redirect } from "next/navigation";

export default async function Page({ params }: { params: { id: number } }) {
    const updatePlateGroupAction = async (
        currentState: FormState,
        formData: FormData
    ) => {
        "use server";

        const plateGroupData = {
            id: formData.get("id") as number | null,
            name: formData.get("name") as string,
            description: formData.get("description") as string,
        };

        if (!plateGroupData.name) {
            return {
                errors: {
                    name: ["Name is required"],
                },
            };
        }

        if (!plateGroupData.description) {
            return {
                errors: {
                    description: ["Description is required"],
                },
            };
        }

        const response = await updatePlateGroupApi(
            params.id,
            plateGroupData.name,
            plateGroupData.description
        );

        if (!response.success) {
            return {
                errors: response.errors,
            };
        }

        redirect("/plategroups/" + params.id);
    };

    const plateGroupResponse = await getPlateGroupApi(params.id, false, false);

    if (plateGroupResponse.success) {
        if (!plateGroupResponse.data) {
            return notFound();
        }

        const plategroup: PlateGroup = plateGroupResponse.data!;

        return (
            <div className="max-w-7xl mx-auto mt-12">
                <h1 className="text-3xl font-bold">Edit Plate Group</h1>
                <p>
                    Edit the plate group&apos;s name and description. A plate
                    group is used to group plates together. They are primarily
                    used to apply thresholds to multiple plates at once.
                </p>
                <Form
                    action={updatePlateGroupAction}
                    submitButton={false}
                    className="max-w-sm mx-auto mt-4"
                >
                    <label className="form-control" id="name">
                        <div className="label">
                            <span className="label-text">Name</span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <TagIcon />
                            <input
                                type="text"
                                placeholder="Name"
                                name="name"
                                required
                                defaultValue={plategroup.name}
                            />
                        </label>
                    </label>
                    <label className="form-control" id="description">
                        <div className="label">
                            <span className="label-text">Name</span>
                        </div>
                        <label className="textarea textarea-bordered flex items-center gap-2">
                            <HamburgerIcon />
                            <textarea
                                className="grow"
                                placeholder="Description"
                                name="description"
                                required
                                defaultValue={plategroup.description}
                            />
                        </label>
                    </label>
                    <div id="buttons" className="grid grid-cols-2 gap-4">
                        <a
                            className="btn btn-outline"
                            href={`/plategroups/${plategroup.id}`}
                        >
                            Cancel
                        </a>
                        <button className="btn btn-primary" type="submit">
                            Save Changes
                        </button>
                    </div>
                </Form>
            </div>
        );
    } else {
        return ErrorPageComponent(plateGroupResponse.statusCode);
    }
}
