import deleteUserAction from "@/app/actions/deleteUserAction";
import { BinIcon } from "../icons/BinIcon";
import { Modal } from "./Modal";

export const DeleteUserModal = (props: { user: User }) => {
    return (
        <Modal
            id={`modal-${props.user.id}`}
            title={`Delete User`}
            body={`Are you sure you want to delete ${props.user.fullName}?`}
            confirm={{
                action: deleteUserAction,
                data: { userId: props.user.id.toString() },
            }}
            button={
                <div className="cursor-pointer tooltip" data-tip="Delete User">
                    <BinIcon className="h-5 w-5" />
                </div>
            }
        />
    );
};
