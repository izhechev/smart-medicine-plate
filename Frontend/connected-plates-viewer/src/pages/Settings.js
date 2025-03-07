import {Card, Tabs, Title} from "@mantine/core";
import { AlarmingSettings } from "../components/Settings/AlarmingSettings";
import {IconCpu} from "@tabler/icons";
import {PlateTypes} from "../components/Settings/PlateTypes";

export const Settings = () => {
    return (
        <>
            <Title style={{marginBottom: '0.5em'}}>Settings</Title>
            <Tabs radius="md" defaultValue="plateTypes">
                <Tabs.List>
                    <Tabs.Tab value="plateTypes" icon={<IconCpu size={14} />}>Plate Types</Tabs.Tab>
                    <Tabs.Tab value="oldThresholds" icon={<IconCpu size={14} />}>Old Threshold settings</Tabs.Tab>
                </Tabs.List>
                
                <Tabs.Panel value="plateTypes">
                    <PlateTypes />
                </Tabs.Panel>

                <Tabs.Panel value="oldThresholds">
                    <Title order={3}>Alarming</Title>
                    {/*<AlarmingSettings />*/}
                </Tabs.Panel>
            </Tabs>
        </>
    );
  };
  