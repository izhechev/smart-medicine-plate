import { MongoClient } from "mongodb";
import { decodePayload } from '../message_decoder/decoder.js';


const connectionString = "mongodb://root:rootpassword@mongodb_container:27017/?authMechanism=DEFAULT";
// const connectionString = process.env.MONGODB_CONNECTION_STRING;
console.log('constring', connectionString);

export async function readData() {
  const client = new MongoClient(connectionString);
  try {
    const database = client.db('connectedplates');
    const testdata = database.collection('timedata');
    let foundData = await testdata.find({}).toArray();
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function updatePlateName(plateImei, plateName) {
  const client = new MongoClient(connectionString);
  let filter = { "IMEI": parseInt(plateImei) };
  let updateDoc = {
    $set: {
      name: plateName,
    }
  }
  console.log('Updating plate with imei: ' + plateImei + ' and new name: ' + plateName);

  try {
    const database = client.db('connectedplates');
    const plates = database.collection('plates');
    let result = await plates.updateOne(filter, updateDoc);
    return result.matchedCount;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function addPlate(plateData) {
  const client = new MongoClient(connectionString);
  try {
    const database = client.db('connectedplates');
    const timedata = database.collection('plates');
    let insertObj = {
      IMEI: plateData.IMEI,
      name: plateData.name,
      plateType: plateData.plateType,
      added: new Date()
    }
    const result = await timedata.insertOne(insertObj);
    return result.insertedId;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function deletePlate(plateImei) {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const timedata = database.collection('plates');
    let query = { "IMEI": parseInt(plateImei) };
    console.log('Deleting with query: ', query);
    const result = await timedata.deleteOne(query);
    return result;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function readAllPlates() {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const plates = database.collection('plates');
    let foundData = await plates.find({}).toArray();
    console.log(foundData)
    return foundData;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function readAllPlateData(plateImei) {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const testdata = database.collection('timedata');
    let query = { "message.IMEI": parseInt(plateImei) };
    let options = { sort: { timestamp: -1 } };
    let foundData = await (await testdata.find(query, options).toArray());
    return foundData;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

async function readLatestBatteryData(plateImei) {
  const client = new MongoClient(connectionString);
  try {
    const database = client.db('connectedplates');
    const testdata = database.collection('timedata');
    let query = {
      'message.IMEI': parseInt(plateImei),
      'message.battery': {
        '$exists': true
      }
    }; let options = { sort: { timestamp: -1 } };
    let foundData = await (await testdata.findOne(query, options));
    // console.log('Battery: ', foundData);
    return foundData;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function readLatestPlateData(plateImei) {
  let plateBattery = await readLatestBatteryData(plateImei);

  const client = new MongoClient(connectionString);
  try {
    const database = client.db('connectedplates');
    const testdata = database.collection('timedata');
    let query = { "message.IMEI": parseInt(plateImei) };
    let options = { sort: { timestamp: -1 } };
    let foundData = await (await testdata.findOne(query, options));
    if (foundData) {
      foundData.message.battery = plateBattery?.message.battery;
    }
    return foundData;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function addReadings(hexPayload) {
  const decodedData = decodePayload(hexPayload);

  console.log(decodedData.IMEI);

  const client = new MongoClient(connectionString);
  try {
    await client.connect();
    const database = client.db('connectedplates');
    const timedata = database.collection('timedata');
    const plates = database.collection('plates');
    const plateTypes = database.collection('plateTypes');

    const { day, month, year } = decodedData.date; // Extract day, month, and year components

    const doc = {
      metadata: { type: 'espdata' },
      timestamp: new Date(),
      message: {
        IMEI: decodedData.IMEI,
        temperature: decodedData.temperature,
        humidity: decodedData.humidity,
        gforce: decodedData.gForce,
        battery: decodedData.battery,
        light: decodedData.light,
        date: day,
        month,
        year,
        message: hexPayload.toString(),
      },
    };

    const result = await timedata.insertOne(doc);

    //THRESHOLD CHECKS
    let plateQuery = { "IMEI": decodedData.IMEI };
    let plate = await plates.findOne(plateQuery);

    let plateTypeQuery = { "name": plate.plateType };
    let plateType = await plateTypes.findOne(plateTypeQuery);


    if(decodedData.temperature > plateType.thresholds.temperature.maximum || decodedData.temperature < plateType.thresholds.temperature.minimum ) {
      global.toBoardMessages.set(decodedData.IMEI.toString(), Buffer.from([0x0C]));
      console.log("TEMPERATURE THRESHOLD BREACHED!");
    } else if(decodedData.humidity > plateType.thresholds.humidity.maximum || decodedData.humidity < plateType.thresholds.humidity.minimum) {
      global.toBoardMessages.set(decodedData.IMEI.toString(), Buffer.from([0x20]));
      console.log("HUMIDITY THRESHOLD BREACHED!");
    } else if(decodedData.light > plateType.thresholds.ultraVioletExposureMaximum) {
      global.toBoardMessages.set(decodedData.IMEI.toString(), Buffer.from([0x3E]));
      console.log("ULTRAVIOLET THRESHOLD BREACHED!");
    } else if(decodedData.battery < plateType.thresholds.batteryMinimum) {
      global.toBoardMessages.set(decodedData.IMEI.toString(), Buffer.from([0x2A]));
      console.log("BATTERY THRESHOLD BREACHED!");
    }

  } catch (err) {
    console.log(err);
  } finally {
    client.close();
  }
}



export async function addMultipleReadings(readings) {
  // console.log(readings);
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const timedata = database.collection('timedata');

    const result = await timedata.insertMany(readings);
    if (result.insertedCount === readings.length) {
      console.log('All data was inserted in the DB.');
    }
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}