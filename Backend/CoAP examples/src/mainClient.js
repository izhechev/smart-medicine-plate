function toBits(number, numBits) {
    // Convert the number to binary string
    let binaryString = number.toString(2);

    // Pad the binary string with leading zeros if necessary
    while (binaryString.length < numBits) {
        binaryString = "0" + binaryString;
    }

    return binaryString;
}

function binaryToHex(binaryString) {
    // Pad the binary string with leading zeros to ensure it's divisible by 4
    while (binaryString.length % 4 !== 0) {
        binaryString = "0" + binaryString;
    }

    var hexString = "";
    // Convert each group of 4 bits to its hexadecimal equivalent

    for (var i = 0; i < binaryString.length; i += 4) {
        var nibble = binaryString.substr(i, 4);
        var hexDigit = parseInt(nibble, 2).toString(16);
        hexString += hexDigit;
    }

    // Remove leading zeros
    if (hexString.length % 2 !== 0) {
        hexString = hexString.substring(1, hexString.length);
    }

    return hexString;
}

const serialNumber = 123456;
const dateTime = 1717091950;
const light = 3;
//number between 15 and 20
const temperature = 25;
//number between 30 and 40
const humidity = 50;
const battery = 80;
const gForceWarning = 1;

const serialNumberBits = toBits(serialNumber, 20);
const dateTimeBits = toBits(dateTime, 32);
const lightBits = toBits(light, 4);
const temperatureBits = toBits(temperature, 8);
const humidityBits = toBits(humidity, 8);
const batteryBits = toBits(battery, 7);
const gForceWarningBits = toBits(gForceWarning, 1);

console.log("Serial Number: " + serialNumberBits.replace(/(.{4})/g, "$1 "));
console.log("Date Time: " + dateTimeBits.replace(/(.{4})/g, "$1 "));
console.log("Light: " + lightBits.replace(/(.{4})/g, "$1 "));
console.log("Temperature: " + temperatureBits.replace(/(.{4})/g, "$1 "));
console.log("Humidity: " + humidityBits.replace(/(.{4})/g, "$1 "));
console.log("Battery: " + batteryBits.replace(/(.{4})/g, "$1 "));
console.log("G-Force Warning: " + gForceWarningBits.replace(/(.{4})/g, "$1 "));

const binaryString =
    serialNumberBits +
    dateTimeBits +
    lightBits +
    temperatureBits +
    humidityBits +
    batteryBits +
    gForceWarningBits;

const hexString = binaryToHex(binaryString);

console.log("Binary String: " + binaryString);

console.log("Hex String: " + hexString);

const coap = require("coap");
const req = coap.request({ host: "127.0.0.1", pathname: "home/query" }); // Localhost
// const req = coap.request({ host: "144.178.123.231", port: 5683 }); // Ericsson Server

let payload = hexString;

console.log("Payload: " + payload);

req.write(Buffer.from(payload, "hex"));

req.on("response", (res) => {
    res.pipe(process.stdout);
    const responseByte = res.payload.readUInt8(0);
    const identify = (responseByte & 0x01) >> 0 === 1;
    const light = (responseByte & 0x02) >> 1 === 1;
    const temperature = (responseByte & 0x04) >> 2 === 1;
    const humidity = (responseByte & 0x08) >> 3 === 1;
    const battery = (responseByte & 0x10) >> 4 === 1;
    const gForceWarning = (responseByte & 0x20) >> 5 === 1;

    console.log("Response received: " + responseByte.toString(2));
    console.log("Identify: " + identify);
    console.log("Light: " + light);
    console.log("Temperature: " + temperature);
    console.log("Humidity: " + humidity);
    console.log("Battery: " + battery);
    console.log("G-Force Warning: " + gForceWarning);
});

req.end();
