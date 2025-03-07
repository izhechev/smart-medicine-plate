# Connected plates CoAP backend
This project contains a simple backend that opens a CoAP server and listens to incoming messages. All messages received that have more than a certain length will be tried to parsed and then send to a time series MongoDB collection.   
This project also runs a REST API used by the frontend. This REST API can provide the frontend with the data it needs to work.      
The backend contains of multiple parts, the NodeJS backend, a MongoDB database and a React frontend. To start all these parts together Docker has been used. The individual parts can be run individually but it is recommended to use Docker to easyly run everything together.

----  

## To run using docker:
First build the image, then start running the containers:
- `docker-compose build`
- `docker-compose up -d`  

3 containers will be started. One containing the MongoDB database. One containing the React frontend. One containing the backend NodeJS app.  

*Note, the connection url in the ./database/db.js folder assumes that the mongodb container is called: mqtt_mongodb_container_1. If this is not the case, rename mqtt_mongodb_container_1 in the connection string to the actual name of the container.  
The same goes for the name of the MQTT container in main.js!*

---

## Deploying

We deployed this project on a Intel NUC. It is running on a network with the right ports forwarded so we can access the backend from everywhere. Off course, the final project should be hosted on the Ericsson Servers but this Intel NUC shows that it would be easy to deploy the project using Docker on the Ericsson servers.   
We first tried to deploy the project on a Raspberry Pi 3. This did not work because the database does not support the chip on this Pi. However, we did not test this but the project might run on a Raspberry Pi 4. This is something the next group could research.

--- 

## Database:
A mongodb database is included. I recommend using Docker Compass to view the database data.  
In case the database is empty: make a database called: connectedplates  
Add a time series collection called: timedata  
- timefield name: timestamp  
- metafield name: metadata  
- Seconds (2 weeks): 1209600

Add a normal collection called: thresholds.    
An example object for this collection would be: {"sensor": "temperature", "low": 0, "high": 50}    
Also add a normal collection called: plates. This collection will be used to store all the plates that are connected to the system.

## NodeJS backend
A NodeJS backend is included. The code for this can be found in the src folder. This NodeJS backend takes care of the CoAP server, running an API and connecting to the database.

## React frontend   

A React frontend is included. The code for this can be found a few folders up in the frontend folder. More details about the frontend are in the README file in the frontend folder.
You can log in using the default user "Admin" with password "Admin"

## Manually run only the NodeJS app:
This can be done while developing the NodeJS app. It is a bit easier since it does not require the whole backend to restart on a code change.  
Make sure to have npm installed on your pc. A mongoDB database should also be running. Check the connection URL.
Then run the following commands:
- `npm install`
- `npm start`

### Manually build a backend container:
- First build a docker container using: `docker build . -t mqttbackend`
- Then run it using: `docker run -d --name mqttbackend mqttbackend`  

The container should be found running with the name mqttbackend.