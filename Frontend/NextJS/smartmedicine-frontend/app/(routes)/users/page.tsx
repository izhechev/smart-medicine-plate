import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { PlusIcon } from "@/app/_components/icons/PlusIcon";
import { PendingUsersTable } from "@/app/_components/tables/PendingUserTable";
import { UsersTable } from "@/app/_components/tables/UsersTable";
import { getUsersApi } from "@/app/_lib/api/userApi";
import { useAuth } from "@/app/_lib/auth";

export default async function Page() {
    const usersResponse: ApiResponse<User[]> = await getUsersApi(false);
    const currentUser: CurrentUser | undefined = await useAuth().getUser();
    if (usersResponse.success) {
        if (!usersResponse.data) {
            return <div>No users found</div>;
        }

        const users: User[] = usersResponse.data!;

        return (
            <div className="m-auto w-full max-w-7xl mt-12">
                <div className="flex justify-between">
                    <div>
                        <h1 className="text-2xl font-bold mb-1">Users</h1>
                        <p className="mb-4 text-sm text-gray-600 max-w-3xl">
                            Users are the people who have access to the system.
                            They can be assigned roles to control what they can
                            do.
                        </p>
                    </div>
                    <a href="/users/register" className="btn btn-primary">
                        <PlusIcon className="!opacity-100 !h-5 !w-5" />
                        Add User
                    </a>
                </div>

                <div className="overflow-x-auto">
                    <UsersTable users={users} currentUser={currentUser} />
                    <div>
                        <hr className="mt-10 mb-12 border-[1.5px]"></hr>
                        <h1 className="text-2xl font-bold mb-1">
                            Pending Requests
                        </h1>
                        <p className="mb-4 text-sm text-gray-600 max-w-3xl">
                            Incoming requests from people who have created an
                            account.
                        </p>
                    </div>
                    <PendingUsersTable />
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(usersResponse.statusCode);
    }
}
