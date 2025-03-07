import Form from "@/app/_components/Form";
import { EnvelopeIcon } from "@/app/_components/icons/EnvelopeIcon";
import { KeyIcon } from "@/app/_components/icons/KeyIcon";
import { TagIcon } from "@/app/_components/icons/TagIcon";
import { UserIcon } from "@/app/_components/icons/UserIcon";
import { registerUser } from "@/app/_lib/auth";
import mapFormErrors from "@/app/_lib/utils/formDataMapper";

export default function Register() {
    const sendRegister = async (
        currentState: FormState,
        formData: FormData
    ) => {
        "use server";

        const registerData = {
            userName: formData.get("userName") as string,
            fullName: formData.get("fullName") as string,
            email: formData.get("email") as string,
            profileImage: formData.get("profileImage") as string,
            password: formData.get("password") as string,
            confirmPassword: formData.get("confirmPassword") as string,
        };

        const response = await registerUser(
            registerData.userName,
            registerData.fullName,
            registerData.email,
            registerData.profileImage,
            registerData.password
        );

        if (!response.success) {
            if (!response.errors) return;

            let errors = response.errors;

            errors = mapFormErrors(errors, "username");
            errors = mapFormErrors(errors, "email");
            errors = mapFormErrors(errors, "password");

            return {
                errors: errors,
            };
        } else {
            return {
                message: "User registered successfully",
            };
        }
    };
    return (
        <div className="m-auto max-w-md">
            <div className="p-10 mt-24">
                <h1 className="text-2xl font-semibold mb-1">
                    Register a new user
                </h1>
                <p className="mb-4 text-sm text-gray-600">
                    Please fill out the form below to register a new user
                    account.
                </p>
                <Form
                    action={sendRegister}
                    submitButton={false}
                    className="grid gap-4"
                >
                    <label
                        id="userName"
                        className="input input-bordered flex items-center gap-2"
                    >
                        <UserIcon />
                        <input
                            type="text"
                            className="grow"
                            placeholder="Username"
                            name="userName"
                            autoComplete="off"
                        />
                    </label>
                    <label
                        id="fullName"
                        className="input input-bordered flex items-center gap-2"
                    >
                        <TagIcon />
                        <input
                            type="text"
                            className="grow"
                            placeholder="Full Name"
                            name="fullName"
                            autoComplete="off"
                        />
                    </label>
                    <label
                        id="email"
                        className="input input-bordered flex items-center gap-2"
                    >
                        <EnvelopeIcon />
                        <input
                            type="email"
                            className="grow"
                            placeholder="Email"
                            name="email"
                            autoComplete="off"
                        />
                    </label>
                    <label
                        id="password"
                        className="input input-bordered flex items-center gap-2"
                    >
                        <KeyIcon />
                        <input
                            type="password"
                            className="grow"
                            placeholder="Password"
                            name="password"
                            autoComplete="off"
                        />
                    </label>
                    <label
                        id="confirmPassword"
                        className="input input-bordered flex items-center gap-2"
                    >
                        <KeyIcon />
                        <input
                            type="password"
                            className="grow"
                            placeholder="Confirm Password"
                            name="confirmPassword"
                            autoComplete="off"
                        />
                    </label>
                    <div id="buttons" className="grid grid-cols-2 gap-4">
                        <a className="btn btn-outline" href={`/users`}>
                            Cancel
                        </a>
                        <button className="btn btn-primary" type="submit">
                            Register User
                        </button>
                    </div>
                </Form>
            </div>
        </div>
    );
}
