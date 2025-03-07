const coap = require('coap') 
const server = coap.createServer()

server.on('request', (req, res) => {
    console.log('New request received.');
    console.log('Method: ', req.method);
    console.log('Payload: ', req.payload.toString());
    console.log('Path: ', req.url.split('/')[1]);
    console.log('Query: ', req.payload.toString());
    console.log('-------------------------------------------');
    res.end('Hello ' + req.url.split('/')[1] + '\n')
})

server.listen(() => {
    console.log('server started')
})