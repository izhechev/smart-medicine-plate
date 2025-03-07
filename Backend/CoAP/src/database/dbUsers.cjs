const MongoClient = require("mongodb").MongoClient;
// const connectionString = "mongodb://root:rootpassword@mongodb_container:27017/?authMechanism=DEFAULT";
const connectionString =
  "mongodb://root:rootpassword@mongodb_container:27017/?authMechanism=DEFAULT";

const addUser = async (user) => {
  const client = new MongoClient(connectionString);
  try {
    const database = client.db("connectedplates");
    const data = database.collection("users");

    let insertObj = {
      username: user.username,
      roles: user.roles,
      password: user.password,
      refreshToken: "",
    };
    console.log(insertObj);
    const result = await data.insertOne(insertObj);
    return result;
  } finally {
    client.close();
  }
};

const getUser = async (username) => {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db("connectedplates");
    const data = database.collection("users");
    let query = { username: username };
    let foundData = await data.find(query).toArray();
    return foundData[0];
  } finally {
    client.close();
  }
};

const updateUser = async (user) => {
  const client = new MongoClient(connectionString);
  let query = { username: user.username };
  let updateObj = {
    $set: {
      username: user.username,
      roles: user.roles,
      password: user.password,
      refreshToken: user.refreshToken,
    },
  };

  try {
    const database = client.db("connectedplates");
    const plates = database.collection("users");
    let result = await plates.updateOne(query, updateObj);
    return result.matchedCount;
  } finally {
    client.close();
  }
};

const getUserByToken = async (refreshToken) => {
  const client = new MongoClient(connectionString);

  try {
    const database = client.db("connectedplates");
    const data = database.collection("users");
    let query = { refreshToken: refreshToken };
    let foundData = await data.find(query).toArray();
    return foundData[0];
  } finally {
    client.close();
  }
};

module.exports = { addUser, getUser, getUserByToken, updateUser };
