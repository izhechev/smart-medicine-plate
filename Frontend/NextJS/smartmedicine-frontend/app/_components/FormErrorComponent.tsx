export const FormErrorComponent = (props: {
    name: string;
    errors: { [key: string]: string[] };
}) => {
    const errorKeys = Object.keys(props.errors);
    if (errorKeys.length === 0) {
        return null;
    }

    const errorMessages = errorKeys
        .filter((key) => key.toLowerCase() === props.name.toLowerCase())
        .map((key) => props.errors[key])
        .flat();

    if (errorMessages.length === 0) {
        return null;
    }

    return (
        <div className="rounded-md border-red-300 border-2 bg-red-200 py-2 px-4">
            {errorMessages.map((error, index) => (
                <p key={index}>{error}</p>
            ))}
        </div>
    );
};
