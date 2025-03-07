import Image from "next/image";
import { StarIcon } from "../icons/StarIcon";
import { AddAdminRightsModal } from "../modals/AddAdminRightsModal";
import { DeleteUserModal } from "../modals/DeleteUserModal";
import { RemoveAdminRightsModal } from "../modals/RemoveAdminRightsModal";

export const UsersTable = (props: { users: User[]; currentUser?: CurrentUser }) => {
    const icons = (user: User) => {
        if (user.userName === "admin" || user.id === props.currentUser?.id) {
            return <></>;
        }

        return (
            <div className="grid grid-cols-[max-content,max-content] gap-2">
                {user.roles.includes("Admin") ? (
                    <RemoveAdminRightsModal user={user} />
                ) : (
                    <AddAdminRightsModal user={user} />
                )}
                <DeleteUserModal user={user} />
            </div>
        );
    };

    return (
        <table className="table">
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
                {props.users.map((user) => (
                    <tr className="hover" key={user.id}>
                        <td className="w-16">
                            <a href={`/users/${user.id}`}>
                                <div className="avatar indicator">
                                    {user.roles.includes("Admin") && (
                                        <span className="indicator-item badge badge-warning">
                                            <StarIcon className="h-3 w-3 fill-white opacity-100" />
                                        </span>
                                    )}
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
                        <td>
                            <a
                                href={`/users/${user.id}`}
                                className="font-semibold"
                            >
                                {user.fullName}
                            </a>
                        </td>
                        <td>
                            <a href={`/users/${user.id}`}>{user.userName}</a>
                        </td>
                        <td>
                            <a href={`/users/${user.id}`}>{user.email}</a>
                        </td>
                        <td>{icons(user)}</td>
                    </tr>
                ))}
            </tbody>
        </table>
    );
};
