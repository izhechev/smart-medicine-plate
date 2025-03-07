import Form from "@/app/_components/Form";

function toBits(number: number, numBits: number) {
    // Convert the number to binary string
    let binaryString = number.toString(2);

    // Pad the binary string with leading zeros if necessary
    while (binaryString.length < numBits) {
        binaryString = "0" + binaryString;
    }

    return binaryString;
}

function binaryToHex(binaryString: string) {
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

function mapValue(
    maxValue: number,
    value: number,
    minMap: number,
    maxMap: number
) {
    // Calculate the mapped value
    const mappedValue = ((value - minMap) / (maxMap - minMap)) * maxValue;

    // Clamp the value between 0 and maxValue
    const clampedValue = Math.min(Math.max(mappedValue, 0), maxValue);

    //Round the value to the nearest integer
    const roundedValue = Math.round(clampedValue);

    return roundedValue;
}

export default function Page() {
    async function sendData(prevState: any, formData: FormData) {
        "use server";

        const serialnumber = Number.parseInt(
            formData.get("serialnumber") as string
        );
        const dateTime = Math.floor(new Date().getTime() / 1000) - 1704067200;
        const uv = Number.parseInt(formData.get("uv") as string);
        const temperature = Number.parseInt(
            formData.get("temperature") as string
        );
        const humidity = Number.parseInt(formData.get("humidity") as string);
        const battery = Number.parseInt(formData.get("battery") as string);
        const vibration = formData.get("vibration") === "on";

        const mappedTemperature = mapValue(255, temperature, -20, 80);
        const mappedHumidity = mapValue(255, humidity, 0, 100);

        const serialNumberBits = toBits(serialnumber, 20);
        const dateTimeBits = toBits(dateTime, 32);
        const uvBits = toBits(uv, 4);
        const temperatureBits = toBits(mappedTemperature, 8);
        const humidityBits = toBits(mappedHumidity, 8);
        const batteryBits = toBits(battery, 7);
        const vibrationBits = toBits(vibration ? 1 : 0, 1);

        const binaryString =
            serialNumberBits +
            dateTimeBits +
            uvBits +
            temperatureBits +
            humidityBits +
            batteryBits +
            vibrationBits;

        const hexString = binaryToHex(binaryString);

        const coap = require("coap");

        const req = coap.request({
            host:
                process.env.NODE_ENV === "production"
                    ? "smartmedicine-backend"
                    : "127.0.0.1",
            port: 5683,
            method: "GET",
            pathname: "/home/query",
        });

        console.log("COAP Payload: " + hexString);

        req.write(Buffer.from(hexString, "hex"));

        req.on("response", function (res: any) {
            console.log("COAP Response: " + res.payload.toString());
        });

        req.end();

        return {
            errors: {},
        };
    }

    return (
        <div className="m-auto w-full max-w-sm mt-12">
            <h1 className="text-2xl font-semibold mb-1">Send Data</h1>
            <p className="mb-4 text-sm text-gray-600">
                Send test data to the server.
            </p>
            <Form action={sendData} submitButton={true}>
                {/* 6 digit serial number */}
                <div id="serialnumber">
                    <label htmlFor="serialnumber" className="label label-text">
                        Serial Number
                    </label>
                    <input
                        type="number"
                        name="serialnumber"
                        min="100000"
                        max="999999"
                        required
                        defaultValue={123456}
                        className="input input-bordered w-full"
                    />
                </div>
                {/* UV */}
                <div id="uv">
                    <label htmlFor="uv" className="label label-text">
                        UV
                    </label>
                    <input
                        type="number"
                        name="uv"
                        min="0"
                        max="15"
                        required
                        defaultValue={3}
                        className="input input-bordered w-full"
                    />
                </div>
                {/* Temperature */}
                <div id="temperature">
                    <label htmlFor="temperature" className="label label-text">
                        Temperature
                    </label>
                    <input
                        type="number"
                        name="temperature"
                        min="0"
                        max="100"
                        required
                        defaultValue={50}
                        className="input input-bordered w-full"
                    />
                </div>
                {/* Humidity */}
                <div id="humidity">
                    <label htmlFor="humidity" className="label label-text">
                        Humidity
                    </label>
                    <input
                        type="number"
                        name="humidity"
                        min="0"
                        max="100"
                        required
                        defaultValue={50}
                        className="input input-bordered w-full"
                    />
                </div>
                {/* Battery */}
                <div id="battery">
                    <label htmlFor="battery" className="label label-text">
                        Battery
                    </label>
                    <input
                        type="number"
                        name="battery"
                        min="0"
                        max="100"
                        required
                        defaultValue={50}
                        className="input input-bordered w-full"
                    />
                </div>
                {/* Vibration */}
                <div id="vibration">
                    <label htmlFor="vibration" className="label label-text">
                        Vibration
                    </label>
                    <input
                        type="checkbox"
                        name="vibration"
                        className="checkbox checkbox-bordered"
                    />
                </div>
            </Form>
        </div>
    );
}
