import { Card, Text } from '@mantine/core';
// import { useState, useEffect } from "react";
import moment from 'moment'
import 'moment/locale/en-gb'
import { TempChart } from '../Charts/TempChart';
import { HumidityChart } from '../Charts/HumidityChart';
import { LighChart } from '../Charts/LightChart';
import { IconInfoCircle } from '@tabler/icons';
import { GForceChart } from '../Charts/GForceChart';
import { BatteryChart } from '../Charts/BatteryChart';
moment.locale('en-gb')

const HistoricalPlateData = (props) => {

    return (
        <Card style={{paddingBottom: '5%'}}>
                <div style={{display: 'flex', align: 'center'}}>
                    <IconInfoCircle color='grey' />
                    <Text style={{marginLeft: '0.3em'}}>
                        These charts show all sensor data for this plate/these plates. Hover over the charts and use your mouse wheel to zoom in/out on these charts. Click and hold and move your mouse on a chart to pan around.
                    </Text>
                </div>
                <div style={{display: 'flex', flexWrap: 'wrap', gap: '12px', marginTop: '1em'}}>
                    <TempChart error={props.data.temperature} /> 
                    <HumidityChart error={props.data.humidity} />
                    <LighChart error={props.data.light} />
                    <GForceChart error={props.data.gforce} />
                    <BatteryChart error={props.data.battery} />
                </div> 
            </Card>  
    );
  };
  
  export default HistoricalPlateData;