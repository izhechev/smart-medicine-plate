import { getUsersApi } from "@/app/_lib/api/userApi";
import Image from "next/image";
import { CheckIcon } from "../icons/CheckIcon";
import { CrossIcon } from "../icons/CrossIcon";
import { AcceptPendingAccessAction } from "../modals/AcceptPendingAccessModel";
import { RejectPendingAccessAction } from "../modals/RejectPendingAccessModal";

export const PendingUsersTable = async () => {
    const pendingUsers = await getUsersApi(true);

    if (!pendingUsers.data) {
        return (
            <div>Something went wrong! Contact the system administrator.</div>
        );
    } else {
        let users: User[] = pendingUsers.data;

        if (users.length === 0) {
            return (
                <div>
                    Currently, there are no pending requests from any users.
                </div>
            );
        }

        return (
            <table className="table border-separate border-spacing-y-2">
                <thead>
                    <tr>
                        <th></th>
                        <th>Name</th>
                        <th>Username</th>
                        <th>Email</th>
                        <th>Actions</th>
                    </tr>
                </thead>
                <tbody>
                    {pendingUsers.data.map((user) => (
                        <tr className="hover" key={user.id}>
                            <td className="w-16">
                                <a href={`/users/${user.id}`}>
                                    <div className="avatar indicator">
                                        <div className="w-12 rounded-full">
                                            <Image
                                                src={user.profileImage}
                                                alt={user.userName}
                                                width={48}
                                                height={48}
                                            />
                                        </div>
                                    </div>
                                </a>
                            </td>
                            <td>{user.fullName}</td>
                            <td>{user.userName}</td>
                            <td>{user.email}</td>
                            <td>
                                <div className="grid grid-cols-[max-content,max-content] gap-2">
                                    <AcceptPendingAccessAction user={user} />
                                    <RejectPendingAccessAction user={user} />
                                </div>
                            </td>
                        </tr>
                    ))}
                </tbody>
            </table>
        );
    }
};
