import axios from "axios";
import useAuth from "../hooks/useAuth";

const BASE_URL = process.env.REACT_APP_BACKENDAPIBASEURL;
// const BASE_URL = "http://217.105.58.245:8080";
const options = {};

export const getAllThresholds = async () => {
    console.log("thresholdsAPI USED");
    const {data} = await axios.get(`${BASE_URL}settings/thresholds`, options);
    let thresholdsObj = {
        alarming: true,
        temperature: {
            high: data.find(o => o.sensor === 'temperature')?.high,
            low: data.find(o => o.sensor === 'temperature')?.low,
        },
        humidity: {
            high: data.find(o => o.sensor === 'humidity')?.high,
            low: data.find(o => o.sensor === 'humidity')?.low,
        },
        battery: {
            low: data.find(o => o.sensor === 'battery')?.low,
        },
        light: {
            high: data.find(o => o.sensor === 'light')?.high,
        },
        gforce: {
            high: data.find(o => o.sensor === 'gforce')?.high,
        },
    }
    // console.log('Got the thresholds: ', thresholdsObj);
    return thresholdsObj;
}

export const updateThresholds = async (thresholds) => {
    let array = [];
    const current = await getAllThresholds();
    // console.log('Updating where current is: ', current);
    // console.log('Updating where new thresholds are: ', thresholds);
    if(current.temperature !== thresholds.temperature) {
        array.push({high: thresholds.temperature.high, low: thresholds.temperature.low, sensor: "temperature"});
    }
    if(current.humidity !== thresholds.humidity) {
        array.push({high: thresholds.humidity.high, low: thresholds.humidity.low, sensor: "humidity"});
    }
    if(current.battery !== thresholds.battery) {
        array.push({low: thresholds.battery.low, sensor: "battery"});
    }
    if(current.light !== thresholds.light) {
        array.push({high: thresholds.light.high, sensor: "light"});
    }
    if(current.gforce !== thresholds.gforce) {
        array.push({high: thresholds.gforce.high, sensor: "gforce"});
    }
    if(array.length === 0) {
        return 200;
    }
    const response = await axios.put(`${BASE_URL}settings/thresholds`, array);
    // console.log('This is the response inside', response);
    return response.status;
}