import moment from "moment";

export const LatestDataComponent = (props: {
    data: PlateData[] | undefined;
    thresholds: PlateGroupThreshold | undefined;
}) => {
    if (!props.data || props.data.length === 0) {
        return <div>No latest data found.</div>;
    }

    const plateData = props.data[0];

    const getColoredClass = (
        value: number,
        min: number | undefined,
        max: number | undefined
    ) => {
        if ((min || min === 0) && (max || max === 0)) {
            const minRange = min + min * 0.1;
            const maxRange = max - max * 0.1;

            if (value < min || value > max) {
                return "from-red-300 to-red-500";
            } else if (value <= minRange || value >= maxRange) {
                return "from-orange-300 to-orange-500";
            }
        }
        return "from-green-300 to-green-500";
    };

    return (
        <div className="grid grid-cols-3 gap-4 my-4">
            <div
                className={`rounded-md p-4 bg-gradient-to-br text-left tooltip ${getColoredClass(
                    plateData.temperature,
                    props.thresholds?.temperatureMin,
                    props.thresholds?.temperatureMax
                )}`}
                data-tip={`${((plateData.temperature * 9) / 5 + 32).toFixed(
                    2
                )} °F`}
            >
                Temperature: {plateData.temperature.toFixed(2)} °C
            </div>
            <div
                className={`rounded-md p-4 bg-gradient-to-br ${getColoredClass(
                    plateData.humidity,
                    props.thresholds?.humidityMin,
                    props.thresholds?.humidityMax
                )}`}
            >
                Humidity: {plateData.humidity.toFixed(2)}%
            </div>
            <div
                className={`rounded-md p-4 bg-gradient-to-br ${getColoredClass(
                    plateData.light,
                    props.thresholds?.lightMin,
                    props.thresholds?.lightMax
                )}`}
            >
                UV: {plateData.light}
            </div>
            <div
                className={`rounded-md p-4 bg-gradient-to-br ${plateData.gForce ? "from-red-300 to-red-500" : "from-green-300 to-green-500"}`}
            >
                Vibration: {plateData.gForce ? "Breached" : "Normal"}
            </div>
            <div
                className={`rounded-md p-4 bg-gradient-to-br ${getColoredClass(
                    plateData.batteryPercentage,
                    props.thresholds?.batteryPercentageMin,
                    1000
                )}`}
            >
                Battery: {plateData.batteryPercentage}
            </div>
            <div
                className="rounded-md p-4 bg-gray-200 tooltip text-start"
                data-tip={new Date(plateData.time * 1000).toLocaleString()}
            >
                Last update: {moment(new Date(plateData.time * 1000)).fromNow()}
            </div>
        </div>
    );
};
