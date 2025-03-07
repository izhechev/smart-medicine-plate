import { useEffect, useState } from 'react';
import {
  DataGrid,
  numberFilterFn,
  stringFilterFn,
  createBooleanFilter,
} from 'mantine-data-grid';
import { ActionIcon, Badge, Button, Card, ColorSwatch } from '@mantine/core';
import { CheckIcon } from '@mantine/core';
import { IconGauge, IconPlus, IconTrash, IconAlertTriangle, IconCheck } from '@tabler/icons';
import { Link } from 'react-router-dom';
import { showNotification } from '@mantine/notifications';
import useAxiosPrivate from '../../hooks/useAxiosPrivate';

const baseURL = process.env.REACT_APP_BACKENDAPIBASEURL + "/plates";
// const baseURL = "https://144.178.123.231/api"
// const baseURL = "http://217.105.58.245:8080/plates";


let demoData = [
    {
        online: false,
        name: 'DemoPlate',
        lastOnline: 12,
        batteryPercentage: 15,
        id: '910219840573112'
    },
  ];

export default function PlateGrid(props) {
  const [selected, setSelected] = useState({});
  const [selectedImei, setSelectedImei] = useState([]);
  const [disableButton, setDisableButton] = useState(true);
  const [loading, setLoading] = useState(true);
  const [deleteLoading, setDeleteLoading] = useState(false);
  const [plates, setPlates] = useState([]);
  const axiosPrivate = useAxiosPrivate();

  useEffect(() => {
    if(Object.keys(selected).length === 0) {
        setDisableButton(true);
        setSelectedImei([]);
    }
    else {
        setDisableButton(false);
        let newSelectedImei = [];
        for (const property in selected) {
            let plate = plates[property];
            if(plate) {
                newSelectedImei.push(plate.id);
            }
          }
        setSelectedImei(newSelectedImei);
        console.log('Selected imeis: ', newSelectedImei);
    }
  }, [selected, plates]);

  useEffect(() => {
    console.log('These are the plates: ', props.plates);
    if(!props.plates) {
        console.log('Not');
        setLoading(true);
    }
    else {
        console.log('Yes');
        setTimeout(() => setLoading(false), 1000);
        async function getLatest(IMEI) {
          let results = await axiosPrivate.get('/plates/'+ IMEI +'/latest');
          console.log("I PRINT")
          return results;
        }
        async function processPlates() {
          let newPlates = [];
          
          for (const plate of props.plates) {
            let readings = await getLatest(plate.IMEI);
            if(readings.data === "") {
                console.log("Skipped plate with IMEI: "+plate.IMEI+", no timedata.");
                continue;
            }
            console.log(readings);
            
            newPlates.push({
              online: true,
              name: plate.name,
              lastOnline: readings.data.timestamp,
              batteryPercentage: readings.data.message.battery,
              id: plate.IMEI.toString(),
            });
          }

          //load demoPlate only if there are no other plates
          if(newPlates.length === 0) {
              setPlates(demoData.concat(newPlates));
          } else {
              setPlates(newPlates);
          }

        }
        
        processPlates();
      }
    }, [props]);

  function deletePlate() {
    setDeleteLoading(true);
    let deleteImei = selectedImei[0];

    axiosPrivate.delete(baseURL + deleteImei)
      .then(function (response) {
        setTimeout(function () {
            props.refresh();
            setDeleteLoading(false);
            showNotification({
                title: 'The plate has been deleted',
                message: 'The plate has been succesfully deleted',
                color: 'teal',
                icon: <IconCheck />,
                autoClose: 5000,
            });
        }, 1000);
      })
      .catch(function (error) {
        setDeleteLoading(false);
        showNotification({
            title: 'Something went wrong when deleting the plate',
            message: 'Error details: ' + error,
            color: 'red',
            icon: <IconAlertTriangle />,
            autoClose: false,
        });
        console.log(error);
      });
  }

  return (
    <>
    <Card radius='md' shadow='md'>
    <DataGrid
      loading={loading}
      data={plates}
      striped
      highlightOnHover
      withGlobalFilter
      withPagination
      withColumnFilters
      withSorting
      withColumnResizing
      withRowSelection
      state={{
        rowSelection: selected,
      }}
      onRowSelectionChange={setSelected}
      columns={[
        {
            accessorKey: 'online',
            header: 'Online',
            size: 84,
            cell: (cell) => {
                if (cell.getValue()) {
                  return <ColorSwatch 
                    color='green'
                    sx={{ color: '#fff', cursor: 'pointer' }}
                  >
                  <CheckIcon width={10} />
                  </ColorSwatch>
                  ;
                }
                return <ColorSwatch color="red"></ColorSwatch>;
              },
              filterFn: createBooleanFilter({
                title: 'Online filter',
                trueLabel: 'Online',
                falseLabel: 'Offline',
              }),    
        },
        {
          accessorKey: 'name',
          header: 'Plate name',
          filterFn: stringFilterFn,
        },
        { 
            accessorKey: 'lastOnline',
            header: 'Last message',
            filterFn: numberFilterFn,
            cell: (cell) => {return cell.getValue() + ' min. ago'}
        },
        { 
            accessorKey: 'batteryPercentage',
            header: 'Battery percentage',
            filterFn: numberFilterFn,
            size: 167,
            cell: (cell) => {
                let value = cell.getValue();
                let text = value + '%';
                if (value > 80) return <Badge size='lg' color='green'>{text}</Badge>;
                if (value > 60) return <Badge size='lg' color='lime'>{text}</Badge>;
                if (value > 40) return <Badge size='lg' color='yellow'>{text}</Badge>;
                if (value > 20) return <Badge size='lg' color='orange'>{text}</Badge>;
                return <Badge size='lg' color='red'>{text}</Badge>;
                }
        },
        {
          accessorKey: 'id',
          header: 'IMEI',
          filterFn: stringFilterFn,
        },
      ]}
    />
    </Card>
    <Card radius='md' shadow='md' style={{marginTop: '1%'}}>
    <div style={{display: 'flex', justifyContent: 'space-between'}}>
        <Button component={Link} to={'/plates/' + selectedImei[0]} disabled={disableButton} leftIcon={<IconGauge />}>Go to dashboard</Button>
        <div style={{display: 'flex', alignItems: 'center'}}>
            <ActionIcon loading={deleteLoading} onClick={deletePlate} disabled={disableButton} variant='light'><IconTrash size={28} color='red'/></ActionIcon>
            <Button onClick={() => props.setOpened(true)} color='green' leftIcon={<IconPlus />} style={{marginLeft: '2%'}}>Add new plate</Button>
        </div>
    </div>
    </Card>
    </>
  );
}