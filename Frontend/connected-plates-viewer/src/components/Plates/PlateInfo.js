import { useState, useEffect } from "react";
import { Tabs } from '@mantine/core';
import { IconLivePhoto, IconHistory, IconSettings } from '@tabler/icons';
import LivePlateData from "./LivePlateData";
import HistoricalPlateData from "./HistoricalPlateData";
import PlateSettings from "./PlateSettings";
import useAxiosPrivate from "../../hooks/useAxiosPrivate";

const PlateInfo = (props) => {
    const [plateData, setPlateData] = useState();
    const [errors, setErrors] = useState({temperature: false, humidity: false, light: false, gforce: false, battery: false});
    const axiosPrivate = useAxiosPrivate();

    useEffect(() => {
          getPlateData();

          async function getPlateData() {
            let result = await axiosPrivate.get('/plates/'+ props.imei);
            console.log('Got this plate data: ', result.data);
            setPlateData(result)
          }

    }, [props.imei]);

    if(!plateData || plateData.length === 0) {
        return (
            <Tabs defaultValue="live">
            <Tabs.List>
                <Tabs.Tab value="live" icon={<IconLivePhoto size={14} />}>Live</Tabs.Tab>
                <Tabs.Tab value="historical" icon={<IconHistory size={14} />}>Historical</Tabs.Tab>
                <Tabs.Tab value="settings" icon={<IconSettings size={14} />}>Settings</Tabs.Tab>
            </Tabs.List>
            <Tabs.Panel value="settings" pt="xs">
                <PlateSettings setName={props.setName} plateDetails={props.plateDetails} />
            </Tabs.Panel>
        </Tabs>
        );
    }

    return (
        <Tabs defaultValue="live">
            <Tabs.List>
                <Tabs.Tab value="live" icon={<IconLivePhoto size={14} />}>Latest</Tabs.Tab>
                <Tabs.Tab value="historical" icon={<IconHistory size={14} />}>Historical</Tabs.Tab>
                <Tabs.Tab value="settings" icon={<IconSettings size={14} />}>Settings</Tabs.Tab>
            </Tabs.List>

            <Tabs.Panel value="live" pt="xs">
                <LivePlateData errors={errors} setErrors={setErrors} imei={props.imei} plate={plateData[0]} />
            </Tabs.Panel>
            <Tabs.Panel value="historical" pt="xs">
                <HistoricalPlateData errors={errors} data={plateData} />
            </Tabs.Panel>
            <Tabs.Panel value="settings" pt="xs">
                <PlateSettings setName={props.setName} plateDetails={props.plateDetails} />
            </Tabs.Panel>
        </Tabs>
    );
  };
  
  export default PlateInfo;