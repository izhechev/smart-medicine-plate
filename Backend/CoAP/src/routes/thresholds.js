import express from 'express';
import { readAllThresholds, readThreshold, updateThreshold } from '../database/dbThresholds.js';
var router = express.Router();

router.use(express.json());

// Get all thresholds
router.get('/', async function(req, res){
   let allThresholds = await readAllThresholds();
   res.setHeader('Content-Type', 'application/json');
   res.send(allThresholds);
});

// Get a specific threshold
router.get('/:sensor', async function(req, res){
   let threshold = await readThreshold(req.params.sensor);
   if(threshold) {
    res.setHeader('Content-Type', 'application/json');
    res.send(threshold);
    }
    else {
        res.status(404);
        res.send('The threshold was not found.');
    }
});

// Update a threshold
router.put('/:sensor', async function(req, res){
    let result = await updateThreshold({sensor: req.params.sensor, low: req.body.low, high: req.body.high});
    if(result === -1) {
        res.status(400);
        res.send('Please submit either a low or high value!');
    }
    if(result === 1) {
       res.send('The threshold with sensor: ' + req.params.sensor + ' has been updated.');
    }
    else {
       console.error('Error: The threshold to update does not exist!');
       res.status(404);
       res.send('The threshold was not found.');
    }
 });

 // Update multiple thresholds
router.put('/', async function(req, res){
    if(!Array.isArray(req.body)) {
        res.status(400);
        res.send('Please submit an array containing sensor low/high values!');
        return;
    }
    for(const u of req.body) {
        let result = await updateThreshold({sensor: u.sensor, low: u.low, high: u.high});
        if(result === -1) {
            res.status(400);
            res.send('Please submit either a low or high value for each sensor!');
            return;
        }
    }
    res.send('The sensor thresholds have been updated!');
 });

//export the file
export default router;