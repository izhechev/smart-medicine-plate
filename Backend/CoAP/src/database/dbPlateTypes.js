import { MongoClient } from "mongodb";

const connectionString = "mongodb://root:rootpassword@mongodb_container:27017/?authMechanism=DEFAULT";

export async function readAllPlateTypes() {
    const client = new MongoClient(connectionString);
    try  {
        const database = client.db("connectedplates");
        const plateTypesCollection = database.collection("plateTypes")
        return await plateTypesCollection.find({}).toArray();
    } finally {
        await client.close();
    }
}

export async function addPlateType(plateType) {
    const client = new MongoClient(connectionString);
    try {
        const database = client.db('connectedplates');
        const plateTypes = database.collection('plateTypes');
        plateType.added = new Date();
        const result = await plateTypes.insertOne(plateType);
        return result.insertedId;
    } finally {
        client.close();
        // Ensures that the client will close when you finish/error
    }
}

export async function updatePlateType(plateType) {
    console.log(plateType);
    const client = new MongoClient(connectionString);
    try {
        const database = client.db('connectedplates');
        const plateTypes = database.collection('plateTypes');
        let updateObject = {
            $set: {
                name: plateType.name,
                thresholds: {
                    temperature: {
                        minimum: plateType.thresholds.temperature.minimum,
                        maximum: plateType.thresholds.temperature.maximum,
                    },
                    humidity: {
                        minimum: plateType.thresholds.humidity.minimum,
                        maximum: plateType.thresholds.humidity.maximum
                    },
                    ultraVioletExposureMaximum: plateType.thresholds.ultraVioletExposureMaximum,
                    gForceMaximum: plateType.thresholds.gForceMaximum,
                    batteryMinimum: plateType.thresholds.batteryMinimum
                }
            }
        }

        let result = await plateTypes.updateOne({"name": plateType.name}, updateObject);
        return result.matchedCount;
    } finally {
        client.close();
        // Ensures that the client will close when you finish/error
    }
}