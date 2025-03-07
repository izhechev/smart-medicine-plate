import removeAdminRightsAction from "@/app/actions/removeAdminRightsAction";
import { AdminMinus } from "../icons/AdminMinus";
import { Modal } from "./Modal";

export const RemoveAdminRightsModal = (props: { user: User }) => {
    return (
        <Modal
            id={`remove-admin-rights-modal-${props.user.id}`}
            title={`Remove Admin Rights`}
            body={`Are you sure you want to remove admin rights from ${props.user.fullName}?`}
            confirm={{
                action: removeAdminRightsAction,
                data: { userId: props.user.id.toString() },
            }}
            button={
                <div
                    className="cursor-pointer tooltip"
                    data-tip="Remove Admin Rights"
                >
                    <AdminMinus className="h-5 w-5" />
                </div>
            }
        />
    );
};
