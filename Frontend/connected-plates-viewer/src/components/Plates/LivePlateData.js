import { Card, Title } from '@mantine/core';
import LiveSensorValues from './LiveSensorValues';

const LivePlateData = (props) => {

    return (
        <Card style={{paddingBottom: '1%'}}>
            <Title style={{marginBottom: '2%'}} order={3}>Last received data:</Title>
            <LiveSensorValues errors={props.errors} setErrors={props.setErrors} imei={props.imei} />
        </Card>  
    );
  };
  
  export default LivePlateData;