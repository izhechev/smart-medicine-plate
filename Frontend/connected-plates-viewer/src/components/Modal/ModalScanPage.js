import { Button, NumberInput, Text, Card, Divider, Stepper } from "@mantine/core";
import { useState } from "react";
import QrReader from 'react-qr-reader'

const ModalScanPage = (props) => {
    const [valid, setValid] = useState(false);

    function handleScan(data) {
        if (data) {
            let newData = parseInt(data);

            if(!isNaN(newData)) {
                if(newData.toString().length >= 1 && newData.toString().length <= 17) {
                    console.log('Data: ', newData);
                    props.setPlateIMEI(newData);
                    props.nextPage();
                }
                else {
                    console.log('Error, number not 15 to 17 characters!');
                }
            }
            else {
                console.log('Error, not a number!');
            }
        }
      }
    function handleError(err) {
        console.error(err)
    }
    function handleInput(number) {
        if(number.toString().length >= 1 && number.toString().length <= 17) {
            setValid(true);
            props.setPlateIMEI(number);
        }
        else {
            setValid(false);
        }
    }

    function nextPage() {
        props.nextPage();
    }

    return (
        <>
        <Stepper size="sm" active={0} breakpoint="sm">
            <Stepper.Step/>
            <Stepper.Step/>
            <Stepper.Step/>
        </Stepper>
        <Text style={{marginTop: '1%'}}>Scan QR code or enter IMEI manually:</Text>
        <QrReader
                onScan={handleScan}
                onError={handleError}
                style={{ width: '100%', marginTop: '1%' }}
            />
        <Divider my="xs" label="Or" labelPosition="center" />
        <Card withBorder shadow='md' radius="md"     style={{marginTop: '1%', display: 'flex', flexWrap: 'no-wrap', width: '100%', alignItems: 'end', justifyContent: 'space-between'}}>
            <NumberInput
                style={{flexGrow: '1'}}
                placeholder="IMEI containing 1 to 17 digits"
                label="Enter IMEI"
                withAsterisk
                hideControls
                onChange={handleInput}
            />
            <Button onClick={nextPage} disabled={!valid} style={{marginLeft: '2%'}}>Continue</Button>
        </Card>
        </>
    );
  };
  
  export default ModalScanPage;