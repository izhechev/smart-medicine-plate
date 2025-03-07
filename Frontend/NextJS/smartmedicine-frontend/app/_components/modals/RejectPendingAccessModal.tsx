import rejectPendingAccessAction from "@/app/actions/rejectPendingAccessAction";
import { CrossIcon } from "../icons/CrossIcon";
import { Modal } from "./Modal";

export const RejectPendingAccessAction = (props: { user: User }) => {
    return (
        <Modal
            id={`reject-pending-access-modal-${props.user.id}`}
            title={`Reject Pending Access`}
            body={`Are you sure you want to reject pending access for ${props.user.fullName}?`}
            confirm={{
                action: rejectPendingAccessAction,
                data: { userId: props.user.id.toString() },
            }}
            button={
                <div
                    className="cursor-pointer tooltip"
                    data-tip="Reject Pending Access"
                >
                    <CrossIcon className="h-5 w-5" />
                </div>
            }
        />
    );
};
