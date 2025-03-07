import { connect } from 'mqtt';
import 'dotenv/config';
import { addReadings, readData } from './database/db.js';
import express from 'express';
const app = express();
import verifyJWT from './middleware/verifyJWT.cjs';
import platesRouter from './routes/plates.js';
import thresholdsRouter from './routes/thresholds.js';
import registerRouter from './routes/register.cjs';
import authRouter from './routes/auth.cjs';
import refreshRouter from './routes/refresh.cjs';
import logoutRouter from './routes/logout.cjs';
import plateTypeRouter from './routes/plateTypes.js';
import cors from 'cors';
import coap from 'coap'; 
import cookieParser from 'cookie-parser';
import corsOptions from './config/corsOptions.cjs';
import credentials from './middleware/credentials.cjs';
import { decodePayload } from './message_decoder/decoder.js';

const server = coap.createServer();

global.toBoardMessages = new Map();

server.on('request', (req, res) => {
  console.log('------------------------------------');
  console.log('NEW COAP REQUEST:');
  console.log(req.payload);
  let hexPayload = req.payload.toString('hex');

  if(req.payload) {

    var reversedHexPayload = hexPayload.match(/[a-fA-F0-9]{2}/g).reverse().join('');
    addReadings(hexToBinary(reversedHexPayload));
  }

  res.setOption('Content-Format', 'application/octet-stream');

  let decodedPayload = decodePayload(hexToBinary(reversedHexPayload));

  if(global.toBoardMessages.has(decodedPayload.IMEI.toString())) {
    var messageBack = global.toBoardMessages.get(decodedPayload.IMEI.toString());
  } else {
    var messageBack = Buffer.from([0x00]);
  }

  console.log("IMEI: " + decodedPayload.IMEI);
  console.log("RESPONSE:");
  console.log(global.toBoardMessages);
  console.log(messageBack);


  console.log('------------------------------------');
  res.end(messageBack);
});

function toBinary(n){
  return (parseInt(n, 16).toString(2)).padStart(8, '0');
}

var lookup = {
  '0': '0000',
  '1': '0001',
  '2': '0010',
  '3': '0011',
  '4': '0100',
  '5': '0101',
  '6': '0110',
  '7': '0111',
  '8': '1000',
  '9': '1001',
  'a': '1010',
  'b': '1011',
  'c': '1100',
  'd': '1101',
  'e': '1110',
  'f': '1111',
  'A': '1010',
  'B': '1011',
  'C': '1100',
  'D': '1101',
  'E': '1110',
  'F': '1111'
};

function hexToBinary(s) {
  var ret = '';
  for (var i = 0, len = s.length; i < len; i++) {
    ret += lookup[s[i]];
  }
  return ret;
}

server.listen(() => {
  console.log('CoAP server started');
});


  
app.use(credentials);

// Set cors
app.use(cors(corsOptions));
//app.options('*', cors());

  

// Route handling
app.get('/', (req, res) => {
  res.send('<h2>Hello from Express.js server!!</h2>');
});

app.get('/testing', (req, res) => {
  testData();
  res.send('<h2>Hello from Express.js test!!</h2>');
});

app.use(cookieParser());

app.use('/auth', authRouter);
app.use('/refresh', refreshRouter);
app.use('/logout', logoutRouter);

app.use(verifyJWT);
app.use('/register', registerRouter);
app.use('/plates', platesRouter);
app.use('/settings/thresholds', thresholdsRouter);
app.use('/plateTypes', plateTypeRouter);



// Server setup
app.listen(8080, () => {
  console.log('server listening on port 8080');
});