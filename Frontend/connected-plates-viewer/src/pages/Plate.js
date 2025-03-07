import { Button, Title, Text, Badge } from '@mantine/core';
import { IconArrowBack } from '@tabler/icons';
import { useParams } from 'react-router-dom';
import { Link } from 'react-router-dom';
import PlateInfo from '../components/Plates/PlateInfo';
import {useEffect, useState} from "react";
import useAxiosPrivate from '../hooks/useAxiosPrivate';

const Plate = () => {
    const { id } = useParams();
    const [name, setName] = useState();
    const [plateDetails, setPlateDetails] = useState();
    const axiosPrivate = useAxiosPrivate();

    function identifyPlate() {
        axiosPrivate.post('/plates/identify', {"IMEI": id});
    }

    function clearLed() {
        axiosPrivate.post('/plates/clearLed', {"IMEI": id});
    }

    useEffect(() => {
        getPlateData();

        async function getPlateData() {
            let result = await axiosPrivate.get('/plates');
            let plate = result.find(e => e.IMEI === parseInt(id));
            setName(plate.name);
            setPlateDetails(plate);
          }
    }, [id]);



    return (
        <>
            <Button component={Link} to='/plates' leftIcon={<IconArrowBack />}>Go back</Button>
            <Button onClick={() => identifyPlate()}>Identify</Button>
            <Button onClick={() => clearLed()}>Clear LED</Button>
            <Title style={{marginTop: '1%'}}>{name}</Title>
            <div style={{display: 'flex'}}>
                <Text style={{marginBottom: '1%'}}>IMEI: {id}</Text>
                <Badge style={{marginLeft: '1%'}} color='green' size='lg'>Online</Badge>
            </div>
            <div>
                <PlateInfo setName={setName} plateDetails={plateDetails} imei={id} />
            </div>
        </>
    );
  };
  
  export default Plate;