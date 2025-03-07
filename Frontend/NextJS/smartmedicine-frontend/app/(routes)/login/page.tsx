import { KeyIcon } from "@/app/_components/icons/KeyIcon";
import { UserIcon } from "@/app/_components/icons/UserIcon";
import { login } from "@/app/_lib/auth";
import { redirect } from "next/navigation";
import Link from "next/link";
import Form from "@/app/_components/Form";

export default function Page() {
    async function sendLogin(
        currentState: FormState,
        formData: FormData
    ) {
        "use server";

        const loginData = {
            username: formData.get("username") as string,
            password: formData.get("password") as string,
        };  

        const response = await login(loginData.username, loginData.password);

        if (response.success) {
            redirect("/");
        } else {
            return {
                errors: response.errors,
            };
        }
    }

    return (
        <div className="m-auto max-w-md">
            <div className="p-10 mt-24">
                <h1 className="text-2xl font-semibold mb-1">Login</h1>
                <p className="mb-4 text-sm text-gray-600">
                    Please enter your username and password to login.
                </p>
                <Form action={sendLogin} submitButton={true} submitText="Login" className="grid gap-4">
                    <label id="username" className="input input-bordered flex items-center gap-2">
                        <UserIcon />
                        <input
                            type="text"
                            className="grow"
                            placeholder="Username"
                            name="username"
                        />
                    </label>
                    <label id="password" className="input input-bordered flex items-center gap-2">
                        <KeyIcon />
                        <input
                            type="password"
                            className="grow"
                            placeholder="Password"
                            name="password"
                        />
                    </label>
                </Form>
                <a href="/register" className="btn btn-ghost w-full mt-2">
                    Register an account
                </a>
            </div>
        </div>
    );
}
