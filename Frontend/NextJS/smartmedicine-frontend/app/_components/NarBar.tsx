import Image from "next/image";
import { AlarmIcon } from "./icons/AlarmIcon";
import { EricssonIcon } from "./icons/EricssonIcon";
import { GroupIcon } from "./icons/GroupIcon";
import { LogoutIcon } from "./icons/LogoutIcon";
import { PlateIcon } from "./icons/PlateIcon";
import { UserIcon } from "./icons/UserIcon";
import { EditIcon } from "./icons/EditIcon";

export const NavBar = (props: { user: CurrentUser | undefined }) => {
    const logo = (
        <a href="/" className="btn btn-ghost text-xl">
            <EricssonIcon /> Ericsson
        </a>
    );

    const items = (
        <>
            <li>
                <a className="font-semibold text-base" href="/plates">
                    <PlateIcon className="!opacity-100" />
                    Plates
                </a>
            </li>
            <li>
                <a className="font-semibold text-base" href="/plategroups">
                    <GroupIcon className="!opacity-100" />
                    Plate Groups
                </a>
            </li>
            {(props.user && props.user.roles && props.user.roles.includes("Admin") &&
            <li>
                <a className="font-semibold text-base" href="/users">
                    <UserIcon className="!opacity-100" />
                    Users
                </a>
            </li>
            )}
            <li>
                <a className="font-semibold text-base" href="/alarms">
                    <AlarmIcon className="!opacity-100" />
                    Alarms
                    <div className="badge badge-primary">
                        {props.user?.alarmCount}
                    </div>
                </a>
            </li>
        </>
    );

    if (props.user) {
        return (
            <div className="m-auto w-full max-w-[92rem]">
                <div className="navbar bg-base-100 !px-0">
                    <div className="navbar-start">{logo}</div>
                    <div className="navbar-center hidden lg:flex">
                        <ul className="menu menu-horizontal px-1">{items}</ul>
                    </div>
                    <div className="navbar-end">
                        <div className="dropdown dropdown-end">
                            <div
                                tabIndex={0}
                                role="button"
                                className="btn btn-ghost lg:hidden"
                            >
                                <svg
                                    xmlns="http://www.w3.org/2000/svg"
                                    width="2em"
                                    height="2em"
                                    viewBox="0 0 16 16"
                                >
                                    <path
                                        fill="none"
                                        stroke="currentColor"
                                        strokeLinecap="round"
                                        strokeLinejoin="round"
                                        strokeWidth="1.5"
                                        d="M2.75 12.25h10.5m-10.5-4h10.5m-10.5-4h10.5"
                                    />
                                </svg>
                            </div>
                            <ul
                                tabIndex={0}
                                className="menu menu-sm dropdown-content mt-3 z-[1] p-2 shadow bg-base-100 rounded-box w-52"
                            >
                                {items}
                            </ul>
                        </div>
                        <details className="dropdown dropdown-end">
                            <summary className="m-1 list-none">
                                <div className="avatar">
                                    <div className="w-12 rounded-full cursor-pointer">
                                        <Image
                                            src={props.user.profileImage}
                                            alt="Profile"
                                            width={48}
                                            height={48}
                                            className="rounded-full"
                                        />
                                    </div>
                                </div>
                            </summary>
                            <ul className="p-2 shadow menu dropdown-content z-[1] bg-base-100 rounded-box">
                                <li>
                                    <div className="flex flex-col items-start">
                                        <h2 className="text-base font-bold">
                                            {props.user.fullName}
                                        </h2>
                                        <h3 className="truncate">
                                            {props.user.email}
                                        </h3>
                                    </div>
                                </li>
                                <hr />
                                <li>
                                    <a href="/changepassword">
                                        <EditIcon />
                                        Change password
                                    </a>
                                </li>
                                <li>
                                    <a href="/logout">
                                        <LogoutIcon />
                                        Logout
                                    </a>
                                </li>
                            </ul>
                        </details>
                    </div>
                </div>
            </div>
        );
    } else {
        return (
            <div className="m-auto w-full max-w-[92rem]">
                <div className="navbar bg-base-100">
                    <div className="navbar-start">{logo}</div>
                    <div className="navbar-center hidden lg:flex"></div>
                    <div className="navbar-end"></div>
                </div>
            </div>
        );
    }
};
