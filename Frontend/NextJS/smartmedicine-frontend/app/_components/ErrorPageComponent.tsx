import { notFound } from "next/navigation";

export const ErrorPageComponent = (statusCode: number) => {
    switch (statusCode) {
        case 404:
            return notFound();
        case 401 || 403:
            return (
                <h1>
                    {statusCode} - You are not authorized to perform this action
                </h1>
            );
        default:
            return <h1>{statusCode} - An Error Occurred</h1>;
    }
};
