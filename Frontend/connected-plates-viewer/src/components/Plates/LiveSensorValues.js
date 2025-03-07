import { Card, Text, HoverCard } from '@mantine/core';
import "../../styles/sensorvalues.css";
import BatteryGauge from 'react-battery-gauge';
import { useState, useEffect, useRef } from "react";
import moment from 'moment';
import { IconCalendar, IconTemperature, IconDroplet, IconSun, IconAlertTriangle } from '@tabler/icons';
import 'moment/locale/en-gb'
import useAxiosPrivate from '../../hooks/useAxiosPrivate';
moment.locale('en-gb')

const url = "/plates/";

const LiveSensorValues = (props) => {
    let errors = props.errors;
    let setErrors = props.setErrors;
    const axiosPrivate = useAxiosPrivate();
    

    const [plateData, setPlateData] = useState();
    const ref = useRef(null);
    const [error, setError] = useState(false);

    useEffect(() => {
        setError(false);
        for(const p in errors) {
            if(errors[p] === true) {
                setError(true);
            }
        }
    }, [errors]);

    useEffect(() => {
        axiosPrivate.get(url + props.imei + '/latest').then((data) => {
            setPlateData(data.data);
            console.log('Got the plate data...');
          });

        ref.current = setInterval(() => {
            axiosPrivate.get(url + props.imei + '/latest').then((data) => {
                setPlateData(data.data);
                console.log('Got the plate data...');
              });
        }, 2500);

        return () => clearInterval(ref.current);

    }, [props.imei]);

    return (
        <>
        <div style={{display: 'flex', flexWrap: 'wrap', gap: '20px'}}>
            <Card onClick={() => setErrors({...errors, ...{temperature: !errors.temperature}})} id='contentdiv' className={error.temperature ? '' : ''} style={{background: errors.temperature ? 'rgba(237, 12, 12, 0.7)' : 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    {errors.temperature ? <IconAlertTriangle style={{marginRight: '0.5em'}} /> : null}   
                    <Text weight={500}>Temperature</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                <IconTemperature size='3vmax' />
                    <p style={{fontSize: '4vmax'}}>{plateData?.message?.temperature}°C</p>
                </div>
            </Card>  
            <Card onClick={() => setErrors({...errors, ...{humidity: !errors.humidity}})} id='contentdiv' style={{background: errors.humidity ? 'rgba(237, 12, 12, 0.7)' : 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    {errors.humidity ? <IconAlertTriangle style={{marginRight: '0.5em'}} /> : null}   
                    <Text weight={500}>Humidity</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                    <p style={{fontSize: '4vmax'}}><IconDroplet size='3vmax' />{plateData?.message?.humidity}%</p>
                </div>
            </Card>  
            <Card onClick={() => setErrors({...errors, ...{light: !errors.light}})} id='contentdiv' style={{background: errors.light ? 'rgba(237, 12, 12, 0.7)' : 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    {errors.light ? <IconAlertTriangle style={{marginRight: '0.5em'}} /> : null}   
                    <Text weight={500}>UV light</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                        <p style={{fontSize: '2.8vmax'}}><IconSun size='2.4vmax' />{plateData?.message?.light} mW/m2</p>
                </div>
            </Card>
            <Card onClick={() => setErrors({...errors, ...{gforce: !errors.gforce}})} id='contentdiv' style={{background: errors.gforce ? 'rgba(237, 12, 12, 0.7)' : 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    {errors.gforce ? <IconAlertTriangle style={{marginRight: '0.5em'}} /> : null}   
                    <Text weight={500}>G-force</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                    <p style={{fontSize: '4vmax'}}>{plateData?.message?.gforce} g</p>
                </div>
            </Card>
            <Card onClick={() => setErrors({...errors, ...{battery: !errors.battery}})} id='contentdiv' style={{background: errors.battery ? 'rgba(237, 12, 12, 0.7)' : 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    {errors.battery ? <IconAlertTriangle style={{marginRight: '0.5em'}} /> : null}   
                    <Text weight={500}>Battery</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                    <BatteryGauge style={{width: '65%'}} value={plateData?.message?.battery} padding={5} />
                </div>
            </Card>
            <Card id='contentdiv' style={{background: 'rgba(34,139,230, 0.1)', minWidth: '220px', minHeight: '110px', height: '10vw', width: '20vw'}} withBorder radius='md' shadow='md'>
                <div style={{display: 'flex'}}>
                    <Text weight={500}>Timestamp</Text>
                </div>
                <div style={{display: 'flex', justifyContent: 'center', alignItems: 'center', width: '100%', height: '100%'}}>
                    <IconCalendar /><p style={{fontSize: '2vmax'}}>{moment(plateData?.timestamp).format('L') + ' ' + moment(plateData?.timestamp).format('LT')}</p>
                </div>
            </Card>
        </div>   
        {error ? <Text style={{marginTop: '0.5em'}} color='red'>Warning: The red coloured sensor(s) has/have detected an error. This means that the sensor values may not be correct. Please check the sensors.</Text> : null}
        {/*<p style={{marginTop: '0.5em'}}>Debug message: {plateData?.message?.message}</p>*/}
        </>
    );
    }
  
  export default LiveSensorValues;