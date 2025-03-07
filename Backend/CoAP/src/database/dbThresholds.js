import { MongoClient } from "mongodb";

// const connectionString = "mongodb://root:rootpassword@localhost:27017/?authMechanism=DEFAULT";
const connectionString = "mongodb://root:rootpassword@mongodb_container:27017/?authMechanism=DEFAULT";


export async function readAllThresholds() {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const testdata = database.collection('thresholds');
    let foundData = await testdata.find({}).toArray();
    return foundData;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function readThreshold(sensor) {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db('connectedplates');
    const data = database.collection('thresholds');
    let query = { "sensor": sensor };
    let foundData = await data.find(query).toArray();
    if (foundData.length > 0) {
      return foundData[0];
    }
    else {
      return null;
    }
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}

export async function updateThreshold(threshold) {
  const client = new MongoClient(connectionString);

  let updateDoc = {};
  let filter = { "sensor": threshold.sensor };
  if (threshold.low && threshold.high) {
    updateDoc = {
      $set: {
        low: threshold.low,
        high: threshold.high
      }
    }
  }
  else if (threshold.low) {
    updateDoc = {
      $set: {
        low: threshold.low,
      }
    }
  }
  else if (threshold.high) {
    updateDoc = {
      $set: {
        high: threshold.high
      }
    }
  }
  else {
    return -1;
  }
  console.log('Updating threshold with sensor: ' + threshold.sensor);

  try {
    const database = client.db('connectedplates');
    const plates = database.collection('thresholds');
    let result = await plates.updateOne(filter, updateDoc);
    return result.matchedCount;
  } finally {
    client.close();
    // Ensures that the client will close when you finish/error
  }
}