import addAdminRightsAction from "@/app/actions/addAdminRightsAction";
import { AdminPlus } from "../icons/AdminPlus";
import { Modal } from "./Modal";

export const AddAdminRightsModal = (props: { user: User }) => {
    return (
        <Modal
            id={`add-admin-rights-modal-${props.user.id}`}
            title={`Add Admin Rights`}
            body={`Are you sure you want to add admin rights to ${props.user.fullName}?`}
            confirm={{
                action: addAdminRightsAction,
                data: { userId: props.user.id.toString() },
            }}
            button={
                <div
                    className="cursor-pointer tooltip"
                    data-tip="Add Admin Rights"
                >
                    <AdminPlus className="h-5 w-5" />
                </div>
            }
        />
    );
};
