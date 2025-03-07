import { Card, TextInput, Button, Text } from '@mantine/core';
import { IconDeviceFloppy, IconCheck, IconAlertTriangle } from '@tabler/icons';
import { useState, useEffect } from 'react';
import { showNotification } from '@mantine/notifications';
import moment from 'moment'
import 'moment/locale/en-gb'
import useAxiosPrivate from '../../hooks/useAxiosPrivate';
moment.locale('en-gb')
const baseURL = process.env.REACT_APP_BACKENDAPIBASEURL;
// const baseURL = "https://144.178.123.231/api";

const PlateSettings = (props) => {
    const [plateName, setPlateName] = useState('');
    const [addedDate, setAddedDate] = useState('');
    const [loading, setLoading] = useState(false);
    const axiosPrivate = useAxiosPrivate();
    
    useEffect(() => {
        console.log(props.plateDetails);
        if(props.plateDetails) {
            setPlateName(props.plateDetails.name);
            setAddedDate(moment(props.plateDetails.added).format('lll'));
        }
    }, [props]);

    function submitForm(event) {
        setLoading(true);
        event.preventDefault();
        console.log('Saving name: ', plateName);

        axiosPrivate.put(baseURL + props.plateDetails.IMEI, {
            name: plateName
          })
          .then(function (response) {
            console.log(response);
            setTimeout(function () {
                setLoading(false);
                props.setName(plateName);
                showNotification({
                    title: 'The plate name has been updated',
                    message: 'The new name is: ' + plateName,
                    color: 'teal',
                    icon: <IconCheck />,
                    autoClose: 5000,
                });
            }, 500);
          })
          .catch(function (error) {
            setLoading(false);
            console.log(error);
            
            showNotification({
                title: 'Something went wrong when changing the plate name',
                message: 'Error details: ' + error,
                color: 'red',
                icon: <IconAlertTriangle />,
                autoClose: false,
            });
          });
    }

    return (
        <Card style={{width: '55%'}} withBorder radius='md' shadow='md'>
        <form onSubmit={submitForm}>
            <TextInput
                value={plateName}
                onChange={(event) => setPlateName(event.currentTarget.value)}
                placeholder="Enter a name"
                label="Plate name"
                radius="md"
                withAsterisk
                required
                style={{width: '100%'}}
             />    
             <Button loading={loading} type='submit' style={{marginTop: '1%'}} radius='md' leftIcon={<IconDeviceFloppy />}>
                Save
            </Button>
        </form>      
        <Text style={{marginTop: '1%'}}>This plate was added on: {addedDate}</Text>
        </Card>  
    );
  };
  
  export default PlateSettings;