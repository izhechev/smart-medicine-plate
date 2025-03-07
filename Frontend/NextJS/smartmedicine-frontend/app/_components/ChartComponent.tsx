"use client";

import { Chart } from "react-google-charts";
import { LoadingComponent } from "./LoadingComponent";

export const ChartComponent = (props: {
    title: string;
    min: number;
    max: number;
    data: PlateData[];
    dataKey:
        | "batteryPercentage"
        | "light"
        | "gForce"
        | "temperature"
        | "humidity";
}) => {
    const data = props.data.map((plateData) => {
        return [
            new Date(plateData.time * 1000),
            plateData[props.dataKey],
            props.min,
            props.max,
        ];
    });

    return (
        <Chart
            width={"100%"}
            height={"400px"}
            controls={[
                {
                    controlType: "ChartRangeFilter",
                    controlPosition: "bottom",
                    options: {
                        filterColumnIndex: 0,
                        ui: {
                            chartType: "Line",
                            chartOptions: {
                                height: 50,
                                chartArea: { width: "90%" },
                                colors: ["#4466FF", "#aaa", "#aaa"],
                            },
                        },
                    },
                },
            ]}
            chartType="Line"
            loader={<LoadingComponent />}
            data={[["Date", props.title, "Min", "Max"], ...data]}
            options={{
                hAxis: {
                    title: "Date",
                    format: "dd/MM/yyyy HH:mm",
                },
                legend: {
                    position: "none",
                },
                title: props.title,
                colors: ["#4466FF", "#aaa", "#aaa"],
                backgroundColor: "transparent",
            }}
        />
    );
};
