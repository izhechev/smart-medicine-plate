import acceptPendingAccessAction from "@/app/actions/acceptPendingAccessAction";
import { CheckIcon } from "../icons/CheckIcon";
import { Modal } from "./Modal";

export const AcceptPendingAccessAction = (props: { user: User }) => {
    return (
        <Modal
            id={`accept-pending-access-modal-${props.user.id}`}
            title={`Accept Pending Access`}
            body={`Are you sure you want to accept pending access for ${props.user.fullName}?`}
            confirm={{
                action: acceptPendingAccessAction,
                data: { userId: props.user.id.toString() },
            }}
            button={
                <div
                    className="cursor-pointer tooltip"
                    data-tip="Accept Pending Access"
                >
                    <CheckIcon className="h-5 w-5" />
                </div>
            }
        />
    );
};
