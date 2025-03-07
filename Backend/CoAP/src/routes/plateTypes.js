import express from "express";
import {addPlateType, readAllPlateTypes, updatePlateType} from "../database/dbPlateTypes.js";

const router = express.Router();
let allowedOrigin = 'http://localhost:3000/'

function isBlank(str) {
    return (!str || /^\s*$/.test(str));
}
router.use(express.json());

router.get('/', async function(req, res){
    console.log('GET all plateTypes');
    res.set('Access-Control-Allow-Origin', allowedOrigin);
    let allPlatesTypes = await readAllPlateTypes();
    res.setHeader('Content-Type', 'application/json');
    res.send(allPlatesTypes);
});

router.post('/', function(req, res){
    console.log("POSTREQUEST:")
    console.log(req.body)
    res.set('Access-Control-Allow-Origin', allowedOrigin);
    if(isBlank(req.body.name) || typeof req.body.name !== 'string') {
        res.status = 400;
        res.send('Invalid name supplied');
    }
    addPlateType(req.body);
    res.send('Plate has been added');
});

router.put('/', function(req, res){
    console.log("PUTREQUEST:")
    console.log(req.body)
    res.set('Access-Control-Allow-Origin', allowedOrigin);
    if(isBlank(req.body.name) || typeof req.body.name !== 'string') {
        res.status = 400;
        res.send('Invalid name supplied');
    }
    updatePlateType(req.body);
    res.send('Plate has been added');
});

export default router;