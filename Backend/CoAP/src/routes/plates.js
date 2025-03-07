import express from 'express';
import { addPlate, deletePlate, readAllPlateData, readAllPlates, updatePlateName, readLatestPlateData } from '../database/db.js';
var router = express.Router();

let allowedOrigin = 'http://144.21.41.151:3000'
// let allowedOrigin = 'https://144.178.123.231/api'

function isBlank(str) {
   return (!str || /^\s*$/.test(str));
}

router.use(express.json());

// Get all plates
router.get('/', async function(req, res){
   console.log('GET all plates');
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   let allPlates = await readAllPlates();
   console.log(allPlates)
   res.setHeader('Content-Type', 'application/json');
   res.send(allPlates);
});

// Get data of a specific plate
router.get('/:id', async function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   let plateData = await readAllPlateData(req.params.id);
   res.setHeader('Content-Type', 'application/json');
   res.send(plateData);
});

// Get latest data of a specific plate
router.get('/:id/latest', async function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   let plateData = await readLatestPlateData(req.params.id);
   res.setHeader('Content-Type', 'application/json');
   res.send(plateData);
});

// Delete a plate
router.delete('/:id', async function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   let deleteAmount = await deletePlate(req.params.id);
   if(deleteAmount.deletedCount === 1 ){
      res.send('Deleted plate with IMEI: ' + req.params.id);
   }
   else {
      res.status = 404;
      res.send('This plate does not exist.');
   }
});

// Update a plate
router.put('/:id', async function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   if(isBlank(req.body.name) || typeof req.body.name !== 'string') {
      res.status = 400;
      res.send('Invalid name supplied');
   }
   let result = await updatePlateName(req.params.id, req.body.name);
   if(result === 1) {
      res.send('The plate with IMEI: ' + req.params.id + ' has been updated.');
   }
   else {
      console.error('Error: The plate to update does not exist!');
      res.status = 404;
      res.send('The plate was not found.');
   }
});

// Add a new plate
router.post('/', function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   if(isBlank(req.body.name) || typeof req.body.name !== 'string') {
      res.status = 400;
      res.send('Invalid name supplied');
   }
   if(!isNaN(req.body.IMEI)) {
      if(req.body.IMEI.toString().length >= 1 && req.body.IMEI.toString().length <= 17) {
      }
      else {
         res.status = 400;
         res.send('Invalid IMEI');      
      }
  }
  else {
   res.status = 400;
   res.send('Invalid IMEI');     
  }
  addPlate(req.body);
   res.send('Plate has been added');
});

router.post('/identify', function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   if(!isNaN(req.body.IMEI)) {
      if(req.body.IMEI.toString().length >= 1 && req.body.IMEI.toString().length <= 17) {
      }
      else {
         res.status = 400;
         res.send('Invalid IMEI');
      }
   }
   else {
      res.status = 400;
      res.send('Invalid IMEI');
   }

   console.log(req.body.IMEI);

   global.toBoardMessages.set(req.body.IMEI, Buffer.from([0x48]));

   res.send('Plate will start blinking next time');
});

router.post('/clearLed', function(req, res){
   res.set('Access-Control-Allow-Origin', allowedOrigin);
   if(!isNaN(req.body.IMEI)) {
      if(req.body.IMEI.toString().length >= 1 && req.body.IMEI.toString().length <= 17) {
      }
      else {
         res.status = 400;
         res.send('Invalid IMEI');
      }
   }
   else {
      res.status = 400;
      res.send('Invalid IMEI');
   }

   console.log(req.body.IMEI);

   global.toBoardMessages.delete(req.body.IMEI);

   res.send('Plate will start blinking next time');
});

//export the file
export default router;