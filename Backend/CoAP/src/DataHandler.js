import { parse, stringify } from '@vanillaes/csv'
import { addMultipleReadings, addReadings } from './database/db.js';
import { readAllThresholds } from './database/dbThresholds.js';

let reviver = function (value, row, col) {
    if(row === 1 && col === 1) {
        return value;
    }
    if(row === 1 && col === 2) {
        return value;
    }
    // console.log('Value: ' + value + '. Row: ' + row + '. Col: '+ col);
    return parseFloat(value);
};

export async function testData() {
    let checkSensors = true;
    let thresholds = await readAllThresholds();
    if(thresholds) {
        if(thresholds.length !== 5) {
            checkSensors = false;
        }
    }
}

export async function handleData(data) {
    let thresholds = await readAllThresholds();
    console.log(thresholds);

    let checkSensors = true;
    if(thresholds) {
        if(thresholds.length !== 5) {
            checkSensors = false;
        }
    }

    if(data.length > 100) {
        if(data.charAt(data.length - 1) !== '#') {
            console.log('ERROR: Not all data was received. The last received character was not a # !');
            return;
        }
        console.log('Starting parsing...');
        let parsedData = parse(data, {typed: false}, reviver);
        // console.log('parsed: ', parsedData);
        let imei = parsedData[0][0];
        let beginTime = new Date(parsedData[0][1]);
        let battery = parsedData[0][2];

        let dbreadings = [];
        dbreadings.push(
            {
            "metadata": { "type": "espdata" },
            "timestamp": beginTime,
            "message": {
                IMEI: parseFloat(imei),
                battery: battery,
                message: ''
            },
         });

        // Start on the second line. End one line before the end.
        for(let i = 1; i < parsedData.length; i++) {
            let timestamp = new Date(beginTime.getTime() + (i * 1000));
            let c = parsedData[i];

            // Check if we are at a minute mark
            if(i%60 === 0) {
                if(c)
                dbreadings.push(
                    {
                    "metadata": { "type": "espdata" },
                    "timestamp": timestamp,
                    "message": {
                        IMEI: parseFloat(imei),
                        light: c[0],
                        gforce: c[1],
                        temperature: c[2],
                        humidity: c[3],
                        message: 'Data reading'
                    },
                 });
                // console.log('Reading: ' + i + '. Light: '+ c[0] + ' G-Force: ' + c[1] + ' Temp: '+ c[2] + ' Humidity: '+ c[3]);
            }
            else {
                dbreadings.push(
                    {
                    "metadata": { "type": "espdata" },
                    "timestamp": timestamp,
                    "message": {
                        IMEI: parseFloat(imei),
                        light: c[0],
                        gforce: c[1],
                        message: 'Data reading'
                    },
                 });
                // console.log('Reading: ' + i + '. Light: '+ c[0] + ' G-Force: ' + c[1]);
            }
        }




        // console.log('Dataset starting from: ' + beginTime + ' with imei: ' + imei + ' and battery: ' + battery);
        console.log('Data parsed, sending to DB');
        addMultipleReadings(dbreadings);
        // let reading = {
        //     imei: imei,

        // };
        // addReading();
    }
    else {
        addReading(data);
    }
};

// Check for faulty sensors. If 10 values are the same then return true for error. Return false for no error.
function checkData(sensorList) {
    // Array of last 10 values
    let lastten = [];
    // Loop through the sensor values
    sensorList.map((reading) => {
        lastten.push(reading);
        if(lastten.length === 10) {
            // Check if all values in the array are equal
            if(lastten.every( (val, i, arr) => val === arr[0] )) {
                return true;
            }
            // Remove the first element of the array
            lastten.shift();
        }
    });

    return false;
}