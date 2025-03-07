# Connected plates backend
## Structure:
The CoAP folder contains the Coap backend. In the main folder of the repository is the frontend folder.

---
The structure consists of a seperated NodeJS backend and a React frontend. There is also a MongoDB database. Since we started the project using MQTT there is also a MQTT folder. However, we finished the project with CoAP.
## To run the whole project:
Install Docker on your computer. Go to the folder that contains the docker-compose.yml file with a command prompt. (In this case it is in the CoAP folder.) Then execute the following commands:
- `Docker compose build`
- `Docker compose up`

This will first build both the backend an frontend. Then it will spin up all the containers, backend, frontend and MongoDB. Go to localhost:3000 in your browser. You will see the frontend. The backend is an API accesible at localhost:8080