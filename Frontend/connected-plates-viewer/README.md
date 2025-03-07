# Connected plates viewer

This project contains the frontend of the connected plates project. It is a React app making use of various libraries.

## Running the frontend

First install all dependenies and then run the project. 

- `npm i --force`
- `npm start`

Open [http://localhost:3000](http://localhost:3000) to view it in your browser.

To use it with Docker go to the Backend folder and the CoAP folder and read the README there.

----

Features implemented:

- Viewing all plates
- Viewing a specific plate
- Managing a plate
- Adding a plate
- Seeing latest data (based on db data)
- Faulty sensor feature (click a statistic in the latest data tab to see it working)
- Seeing historical data (not connected to db yet)
- Changing the settings for the alarming feature (also connected to db)