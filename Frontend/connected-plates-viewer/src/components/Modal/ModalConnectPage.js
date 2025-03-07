import { Card, Loader, Stepper, Text } from "@mantine/core";
import { IconDeviceSim1 } from "@tabler/icons";

const ModalConnectPage = (props) => {
    setTimeout(function () {
        props.nextPage();
    }, 1000);

    return (
        <>
        <Stepper size="sm" active={1} breakpoint="sm">
            <Stepper.Step icon={<IconDeviceSim1 />}/>
            <Stepper.Step/>
            <Stepper.Step/>
        </Stepper>
        <Text style={{marginTop: '1%'}}>Turn on the connected plate now.</Text>
        <Card withBorder shadow='md' radius="md" style={{display: 'flex', justifyContent: 'center', marginTop: '5%', flexWrap: 'wrap'}}>
            <Loader style={{flexBasis: '100%'}} size='xl' />
            <Text>Looking for the plate...</Text>
        </Card>
        <Text style={{marginTop: '1%'}}>IMEI: {props.imei}</Text>
        </>
    )
  };
  
  export default ModalConnectPage;