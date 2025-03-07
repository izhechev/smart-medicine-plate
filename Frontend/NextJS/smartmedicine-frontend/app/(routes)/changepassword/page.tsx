import Form from "@/app/_components/Form";
import { KeyIcon } from "@/app/_components/icons/KeyIcon";
import changePasswordAction from "@/app/actions/changePasswordAction";

export default function ChangePassword() {
    return (
        <div className="m-auto max-w-md">
            <div className="p-10 mt-24">
                <h1 className="text-2xl font-semibold mb-1">Change Password</h1>
                <p className="mb-4 text-sm text-gray-600">
                    Please enter your new password.
                </p>
                <Form
                    action={changePasswordAction}
                    submitButton={true}
                    className="grid gap-4"
                >
                    <label id="currentPassword" className="form-control w-full">
                        <div className="label">
                            <span className="label-text">Current Password</span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <KeyIcon />
                            <input
                                type="password"
                                className="grow"
                                placeholder="Current Password"
                                name="currentPassword"
                                autoComplete="off"
                            />
                        </label>
                    </label>
                    <label id="newPassword" className="form-control w-full">
                        <div className="label">
                            <span className="label-text">New Password</span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <KeyIcon />
                            <input
                                type="password"
                                className="grow"
                                placeholder="New Password"
                                name="newPassword"
                                autoComplete="off"
                            />
                        </label>
                    </label>
                    <label id="confirmPassword" className="form-control w-full">
                        <div className="label">
                            <span className="label-text">Confirm Password</span>
                        </div>
                        <label className="input input-bordered flex items-center gap-2">
                            <KeyIcon />
                            <input
                                type="password"
                                className="grow"
                                placeholder="Confirm Password"
                                name="confirmPassword"
                                autoComplete="off"
                            />
                        </label>
                    </label>
                </Form>
            </div>
        </div>
    );
}
