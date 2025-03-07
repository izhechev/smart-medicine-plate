import { Title, Text, Card, Button, TextInput, Stepper } from "@mantine/core";
import { useEffect, useState } from "react";
import PlateTypeSelector from "../Plates/PlateTypeSelector";

const ModalNamePage = (props) => {
    const [name, setName] = useState('');
    const [valid, setValid] = useState(false);
    const [loading, setLoading] = useState(false);

    function nextPage() {
        setLoading(true);
        setTimeout(() => props.nextPage(), 1000);
    }

    function changePlateTypeSelection(newPlateType) {
        console.log("PLATETYPESELECTION: " + newPlateType);
        props.setPlateType(newPlateType);
    }

    useEffect(() => {
        if(name.length > 0) {
            props.setPlateName(name);
            setValid(true);
        }
        else {
            setValid(false);
        }
    }, [name, props]);

    return (
        <>
            <Stepper size="sm" active={2} breakpoint="sm">
                <Stepper.Step/>
                <Stepper.Step/>
                <Stepper.Step/>
            </Stepper>
            <Title style={{marginTop: '1%'}} color={'green'} order={2}>Plate has been found!</Title>
            <Text>You can now give the plate a name.</Text>
            <Card withBorder shadow='md' radius="md" >
            <TextInput
                style={{flexGrow: '1'}}
                placeholder="Name"
                label="Enter name"
                withAsterisk
                onChange={(event) => setName(event.currentTarget.value)} 
            />
            <PlateTypeSelector plateTypeSelectionFunction={changePlateTypeSelection}/>
            <Button loading={loading} onClick={nextPage} style={{marginLeft: '2%'}} >Add plate</Button>
        </Card>
        <Text style={{marginTop: '1%'}}>IMEI: {props.imei}</Text>
        </>
    )
  };
  
  export default ModalNamePage;