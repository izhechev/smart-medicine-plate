import {useEffect, useState} from "react";
import {ActionIcon, Button, Input, Modal, Table} from "@mantine/core";
import useAxiosPrivate from "../../hooks/useAxiosPrivate";
import {IconAdjustments} from "@tabler/icons";

export const PlateTypes = () => {
    const [plateTypes, setPlateTypes] = useState([]);
    const [createModalOpened, setCreateModalOpened] = useState(false);
    const [plateTypeSettingsModalOpened, setPlateTypeSettingsModalOpened] = useState(false);
    const [loading, setLoading] = useState(true);

    const [currentlyEditType, setCurrentlyEditType] = useState({
        name: "loading...",
        thresholds: {
            temperature: {
                minimum: 0,
                maximum: 0,
            },
            humidity: {
                minimum: 0,
                maximum: 0
            },
            ultraVioletExposureMaximum: 0,
            gForceMaximum: 0,
            batteryMinimum: 0
        }
    });

    const axiosPrivate = useAxiosPrivate();

    async function getPlateTypes() {
        axiosPrivate.get("/plateTypes").then((response) => {
            if(response.status !== 200) {
                return;
            }
            setPlateTypes(response.data);
        });
    }

    async function addPlateType() {
        let input = document.getElementById("plateTypeNameInput");

        let newPlateType = {
            name: input.value,
            thresholds: {
                temperature: {
                    minimum: 0,
                    maximum: 100,
                },
                humidity: {
                    minimum: 5,
                    maximum: 10
                },
                ultraVioletExposureMaximum: 2,
                gForceMaximum: 2,
                batteryMinimum: 15
            }
        }

        axiosPrivate.post("/plateTypes", newPlateType)
            .then((response) => {
            if(response.status !== 200) {
                alert("error while adding plate!");
            }

            getPlateTypes();
        })
    }

    function editPlateType(plateType) {
        console.log(plateType);
        setCurrentlyEditType(plateType);
        setPlateTypeSettingsModalOpened(true);
    }

    function saveChangesPlateType() {
        let editedPlateType = {
            name: document.getElementById('editTypeName').value,
            thresholds: {
                temperature: {
                    minimum: document.getElementById('editTypeMinTemp').value,
                    maximum: document.getElementById('editTypeMaxTemp').value,
                },
                humidity: {
                    minimum: document.getElementById('editTypeMinHumidity').value,
                    maximum: document.getElementById('editTypeMaxHumidity').value
                },
                ultraVioletExposureMaximum: document.getElementById('editTypeMaxUV').value,
                gForceMaximum: document.getElementById('editTypeMaxGForce').value,
                batteryMinimum: document.getElementById('editTypeMinBattery').value
            }
        }

        console.log(editedPlateType);

        axiosPrivate.put("/plateTypes", editedPlateType).then((response) => {
            if(response.status !== 200) {
                return;
            }

            getPlateTypes();
            setPlateTypeSettingsModalOpened(false);
        });
    }

    useEffect( () => {
        if(loading) {
            getPlateTypes();
            setLoading(false);
        }
    });

    return (
        <>
            <Modal
                opened={createModalOpened}
                onClose={() => setCreateModalOpened(false)}
                title="Add plate type"
            >
                <Input id="plateTypeNameInput" placeholder="Plate type name"></Input>
                <Button onClick={() => addPlateType()}>Add</Button>
            </Modal>

            <Modal
                opened={plateTypeSettingsModalOpened}
                onClose={() => setPlateTypeSettingsModalOpened(false)}
                title="Edit plate type"
            >
                <Input.Wrapper label="Plate type" required>
                    <Input id="editTypeName" disabled={true} value={currentlyEditType.name}/>
                </Input.Wrapper>
                <Input.Wrapper label="Min temperature" required>
                    <Input id="editTypeMinTemp" type={"number"} defaultValue={currentlyEditType.thresholds.temperature.minimum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Max temperature" required>
                    <Input id="editTypeMaxTemp" type={"number"} defaultValue={currentlyEditType.thresholds.temperature.maximum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Min humidity %" required>
                    <Input id="editTypeMinHumidity" type={"number"} defaultValue={currentlyEditType.thresholds.humidity.minimum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Max humidity" required>
                    <Input id="editTypeMaxHumidity" type={"number"} defaultValue={currentlyEditType.thresholds.humidity.maximum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Max UV exposure" required>
                    <Input id="editTypeMaxUV" type={"number"} defaultValue={currentlyEditType.thresholds.ultraVioletExposureMaximum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Max gforce" required>
                    <Input id="editTypeMaxGForce" type={"number"} defaultValue={currentlyEditType.thresholds.gForceMaximum}/>
                </Input.Wrapper>
                <Input.Wrapper label="Min battery" required>
                    <Input id="editTypeMinBattery" type={"number"} defaultValue={currentlyEditType.thresholds.batteryMinimum}/>
                </Input.Wrapper>
                <Button onClick={() => saveChangesPlateType()}>Save changes</Button>
            </Modal>


            <Button onClick={() => setCreateModalOpened(true)}>Add Type</Button>
            <Table>
                <thead>
                <tr>
                    <th>Name</th>
                    <th>Actions</th>
                    <th>Date added</th>
                </tr>
                </thead>
                <tbody>{
                    plateTypes.map((plateType) => (
                        <tr key={plateType._id[0]}>
                            <td>{plateType.name}</td>
                            <td>
                                <ActionIcon onClick={() => editPlateType(plateType)} color="blue" variant="filled">
                                    <IconAdjustments size={18} />
                                </ActionIcon>
                            </td>
                            <td>{plateType.added}</td>
                        </tr>
                    ))
                }</tbody>
            </Table>
        </>
    )
}