import {NativeSelect} from "@mantine/core";
import {useEffect, useState} from "react";
import useAxiosPrivate from "../../hooks/useAxiosPrivate";

export default function PlateTypeSelector({plateTypeSelectionFunction}) {
    const [plateTypes, setPlateTypes] = useState(["loading..."]);
    const [loading, setLoading] = useState(true);

    const axiosPrivate = useAxiosPrivate();

    async function getPlateTypes() {
        axiosPrivate.get("/plateTypes").then((response) => {
            if(response.status !== 200) {
                return;
            }

            let inputData = response.data.map((plateType) => {
                return plateType.name;
            })

            setPlateTypes(inputData);

            plateTypeSelectionFunction(response.data[0].name);
        });
    }

    useEffect(() => {
        if(loading) {
            getPlateTypes();
            setLoading(false);
        }
    });

    return (
        <>
            <NativeSelect
                data={plateTypes}
                label="Select plate type"
                onChange={(event) => plateTypeSelectionFunction(event.currentTarget.value)}
                withAsterisk
            />
        </>
    )
}