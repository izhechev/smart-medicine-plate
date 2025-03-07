export const GroupThresholdComponent = (props: {
    groupThreshold: PlateGroupThreshold | undefined;
}) => {
    if (!props.groupThreshold) {
        return <></>;
    }

    return (
        <div className="overflow-x-auto">
            <table className="table">
                {/* head */}
                <thead>
                    <tr>
                        <th>Measurement</th>
                        <th>Min</th>
                        <th>Max</th>
                    </tr>
                </thead>
                <tbody>
                    <tr>
                        <td>Temperature</td>
                        <td>{props.groupThreshold.temperatureMin}</td>
                        <td>{props.groupThreshold.temperatureMax}</td>
                    </tr>
                    <tr>
                        <td>Humidity</td>
                        <td>{props.groupThreshold.humidityMin}</td>
                        <td>{props.groupThreshold.humidityMax}</td>
                    </tr>
                    <tr>
                        <td>UV</td>
                        <td>{props.groupThreshold.lightMin}</td>
                        <td>{props.groupThreshold.lightMax}</td>
                    </tr>
                    <tr>
                        <td>Vibration</td>
                        <td>{props.groupThreshold.gForceMin}</td>
                        <td>{props.groupThreshold.gForceMax}</td>
                    </tr>
                    <tr>
                        <td>Battery</td>
                        <td>{props.groupThreshold.batteryPercentageMin}</td>
                        <td>{props.groupThreshold.batteryPercentageMax}</td>
                    </tr>
                </tbody>
            </table>
        </div>
    );
};
