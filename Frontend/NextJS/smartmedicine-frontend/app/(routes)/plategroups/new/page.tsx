import Form from "@/app/_components/Form";
import { HamburgerIcon } from "@/app/_components/icons/HamburgerIcon";
import { TagIcon } from "@/app/_components/icons/TagIcon";
import { createPlateGroupApi } from "@/app/_lib/api/plateGroupApi";
import { redirect } from "next/navigation";

export default function Page() {
    const createPlateGroupAction = async (
        currentState: FormState,
        formData: FormData
    ) => {
        "use server";

        const plateGroupData = {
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

        const response = await createPlateGroupApi(
            plateGroupData.name,
            plateGroupData.description
        );

        if (!response.success) {
            return {
                errors: response.errors,
            };
        }

        redirect("/plategroups");
    };

    return (
        <div className="max-w-7xl mx-auto mt-12">
            <h1 className="text-3xl font-bold">New Plate Group</h1>
            <p>
                A plate group is used to group plates together. They are
                primarily used to apply thresholds to multiple plates at once.
            </p>
            <Form
                action={createPlateGroupAction}
                submitButton={true}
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
                        />
                    </label>
                </label>
                <label className="form-control" id="description">
                    <div className="label">
                        <span className="label-text">Description</span>
                    </div>
                    <label className="textarea textarea-bordered flex items-center gap-2">
                        <HamburgerIcon />
                        <textarea
                            className="grow"
                            placeholder="Description"
                            name="description"
                            required
                        />
                    </label>
                </label>
            </Form>
        </div>
    );
}
