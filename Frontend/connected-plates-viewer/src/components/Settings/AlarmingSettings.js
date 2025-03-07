import { Switch, Card, Title, Text, NumberInput, Affix, Button, Transition, } from "@mantine/core";
import { IconDeviceFloppy, IconCheck, IconTriangle } from "@tabler/icons";
import { useState, useEffect } from "react";
import { showNotification } from '@mantine/notifications';
import { getAllThresholds, updateThresholds } from "../../utils/thresholdsAPI";

export const AlarmingSettings = () => {
    const [loading, setLoading] = useState(false);
    const [options, setOptions] = useState({});
    const [orgOptions, setOrgOptions] = useState({});
    const [changed, setChanged] = useState(false);
    const [changedCount, setChangedCount] = useState(0);

    useEffect(()=>{
        getAllThresholds().then((data) => {setOptions(data); setOrgOptions(data)});
    }, [])  

    useEffect(() => {
        setChangedCount(c => c + 1);
        if(changedCount > 3) {
            if(JSON.stringify(options) === JSON.stringify(orgOptions)) {
                setChanged(false);
            }
            else {
                setChanged(true);
            }
        }
    }, [options])

    const saveSettings = async () => {
        setLoading(true);
        updateThresholds(options).then((result) => {
            if(result === 200) {
                getAllThresholds().then(data => setOrgOptions(data));
                showNotification({
                    title: 'Settings saved',
                    color: 'teal',
                    icon: <IconCheck size={18} />
                });
            }
            else {
                showNotification({
                    title: 'Error when saving settings',
                    color: 'red',
                    icon: <IconTriangle size={18} />
                });
            }
            setLoading(false)
            setChanged(false);
        });
    }

    return (
        <div>
            <Affix position={{ bottom: 30, right: 30 }}>
                <Transition mounted={changed} transition="fade" duration={400} timingFunction="ease">
                    {(styles) => <Button onClick={saveSettings} loading={loading} style={styles} radius='md' shadow='md' leftIcon={<IconDeviceFloppy size={16} />}>
                    Save settings
                </Button>}
                </Transition>
                
            </Affix>
            <Switch
                label="Alarming"
                description="Turn the alarming feature on or off."
                checked={options.alarming}
                onChange={(event) => setOptions({...options, alarming: event.currentTarget.checked})}
            />
            <Card style={{marginTop: '0.5em', width: '50'}} withBorder radius='md' shadow='md'>
                <Title order={4}>Thresholds</Title>
                <Text c='dimmed' size='xs'>Change the thresholds for the alarming function. If the sensor value goes above or under the entered value, the alarming function will be triggered.</Text>
                <Title order={5}>Temperature:</Title>
                <div style={{display: 'flex', gap: 8}}>
                    <NumberInput
                        placeholder="Minimum temperature"
                        label="Minimum"
                        radius="md"
                        parser={(value) => value.replace(/\s°C*|(,*)/g, '')}
                        formatter={(value) => `${value} °C`}
                        value={options.temperature?.low}
                        onChange={(val) => setOptions({...options, ...{temperature: {high: options.temperature.high, low: val}}})}
                        disabled={!options.alarming}
                    />
                    <NumberInput
                        placeholder="Maximum temperature"
                        label="Maximum"
                        radius="md"
                        parser={(value) => value.replace(/\s°C*|(,*)/g, '')}
                        formatter={(value) => `${value} °C`}
                        value={options.temperature?.high}
                        onChange={(val) => setOptions({...options, ...{temperature: {high: val, low: options.temperature.low}}})}
                        disabled={!options.alarming}
                    />
                </div>
                <Title order={5}>Humidity:</Title>
                <div style={{display: 'flex', gap: 8}}>
                    <NumberInput
                        placeholder="Minimum humidity"
                        label="Minimum"
                        radius="md"
                        parser={(value) => value.replace(/\s%*|(,*)/g, '')}
                        formatter={(value) => `${value} %`}
                        value={options.humidity?.low}
                        onChange={(val) => setOptions({...options, ...{humidity: { high: options.humidity.high, low: val}}})}
                        disabled={!options.alarming}
                    />
                    <NumberInput
                        defaultValue={60}
                        placeholder="Maximum humidity"
                        label="Maximum"
                        radius="md"
                        parser={(value) => value.replace(/\s%*|(,*)/g, '')}
                        formatter={(value) => `${value} %`}
                        value={options.humidity?.high}
                        onChange={(val) => setOptions({...options, ...{humidity: {high: val, low: options.humidity.low}}})}
                        disabled={!options.alarming}
                    />
                </div>
                <Title order={5}>Battery:</Title>
                <div style={{display: 'flex', gap: 8}}>
                    <NumberInput
                        placeholder="Enter the minimal battery"
                        label="Minimum"
                        radius="md"
                        parser={(value) => value.replace(/\s%*|(,*)/g, '')}
                        formatter={(value) => `${value} %`}
                        value={options.battery?.low}
                        onChange={(val) => setOptions({...options, ...{battery: {low: val}}})}
                        disabled={!options.alarming}
                    />
                </div>
                <Title order={5}>Light:</Title>
                <div style={{display: 'flex', gap: 8}}>
                    <NumberInput
                        placeholder="Enter the maximum light"
                        label="Maximum"
                        radius="md"
                        parser={(value) => value.replace(/\sLux*|(,*)/g, '')}
                        formatter={(value) => `${value} Lux`}
                        value={options.light?.high}
                        onChange={(val) => setOptions({...options, ...{light: {high: val}}})}
                        disabled={!options.alarming}
                    />
                </div>
                <Title order={5}>G-Force:</Title>
                <div style={{display: 'flex', gap: 8}}>
                    <NumberInput
                        placeholder="Enter the maximum G-Force"
                        label="Maximum"
                        radius="md"
                        parser={(value) => value.replace(/\sg*|(,*)/g, '')}
                        formatter={(value) => `${value} g`}
                        precision={2}
                        step={0.05}
                        value={options.gforce?.high}
                        onChange={(val) => setOptions({...options, ...{gforce: {high: val}}})}
                        disabled={!options.alarming}
                    />
                </div>
            </Card>
        </div>
    );
  };
  