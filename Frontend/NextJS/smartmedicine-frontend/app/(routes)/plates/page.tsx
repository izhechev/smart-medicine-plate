import { ErrorPageComponent } from "@/app/_components/ErrorPageComponent";
import { PlatesTable } from "@/app/_components/tables/PlatesTable";
import { getPlatesApi } from "@/app/_lib/api/plateApi";

export default async function Page() {
    const platesResponse: ApiResponse<Plate[]> = await getPlatesApi();
    if (platesResponse.success) {
        if (!platesResponse.data) {
            return <div>No plates found.</div>;
        }

        const plates: Plate[] = platesResponse.data!;

        return (
            <div className="m-auto w-full max-w-7xl mt-12">
                <h1 className="text-2xl font-bold mb-1">Plates</h1>
                <p className="mb-4 text-sm text-gray-600 max-w-3xl">
                    Plates are the physical devices used to measure data such as
                    temperature, humidity, light and Vibration. They are used to
                    monitor the environment of medicine during production,
                    storage and transportation.
                </p>
                <div className="overflow-x-auto">
                    <PlatesTable plates={plates} />
                </div>
            </div>
        );
    } else {
        return ErrorPageComponent(platesResponse.statusCode);
    }
}
