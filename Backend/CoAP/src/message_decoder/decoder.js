function bufferToHex(buffer) {
  return buffer.toString('hex');
}

  /**
   * Processes a nibble (half-byte) string.
   * @param {string} str - The nibble string to process.
   * @returns {number} - The processed nibble.
   */
  function processNibble(str) {
    str = str.replace(/40/g, '')
    return parseInt(str, 16);
  }

  /**
   * Processes a non-nibble string.
   * @param {string} str - The non-nibble string to process.
   * @returns {number} - The processed non-nibble.
   */
  function processNonNibble(str) {
    const pairs = [];
    let i = 0;
    while (i < str.length) {
      const pair = str[i] + (str[i + 1] || '');
      if (pair !== '40') { 
      pairs.push(pair);
      }
      i += pair.length;
    }
    return parseInt(pairs.join(''), 16);
  }
  
  /**
   * Processes a date string.
   * @param {string} str - The date string to process.
   * @returns {string} - The processed date.
   */
  function processDate(str) {
    const pairs = [];
    let i = 0;
    while (i < str.length) {
      const pair = str[i] + (str[i + 1] || '');
      if (pair !== '40') { 
      pairs.push(pair);
      }
      i += pair.length;
    }
    let result = ''
    for(let i = 0; i < pairs.length; i++) {
      result += parseInt(pairs[i], 16)
    }
    return result;
  }

  
  /**
   * Decodes a payload from a hex string.
   * @param {string} hexPayload - The payload to decode.
   * @returns {object} - The decoded payload.
   */



function decodePayload(payload) {

  console.log(payload);
  console.log(typeof payload);

  // Placeholder object for the decoded metrics
  const decodedMetrics = {
    gForce: parseInt(payload.substring(0,3),2),
    IMEI: parseInt(payload.substring(3, 53), 2),
    date: {
      day: parseInt(payload.substring(53,58), 2),
      month: parseInt(payload.substring(58,62),2),
      year: parseInt(payload.substring(62,69),2)
    },
    time: {
      hour: parseInt(payload.substring(69,74),2),
      minute: parseInt(payload.substring(74,80),2),
      second: parseInt(payload.substring(80,86),2)
    },
    battery: parseInt(payload.substring(86,93),2),
    light: parseInt(payload.substring(93,97),2),
    temperature: parseInt(payload.substring(97,105),2),
    humidity: parseInt(payload.substring(105,112),2)
  };

  return decodedMetrics;
}

export {decodePayload};
  


// let hexString = byteArray.toString('hex');
// console.log(hexString);
// const inputBuffer = Buffer.from([0x40, 0x40, 0x40, 0x40, 0x01, 0x06, 0x12, 0x0b, 0x14, 0x54, 0x01, 0x38, 0x46, 0x54, 0x70, 0x5a, 0x01, 0x10, 0x78]);
// const byteArray = Buffer.from([0x40, 0x40, 0x40, 0x40, 0x01, 0x06, 0x12, 0x0b, 0x14, 0xd4, 0x01, 0x38, 0xc6, 0x54, 0xf0, 0x5a, 0x01, 0x90, 0x78, 0x22, 0x0d, 0x0a]);


// console.log(decodePayload(byteArray))

// console.log(decodePayload('00000000001af40f0617029e8b003000001e1c'))








// for testing purposes

// binary to test with 01000000010000000100000001000000010000000001101000101100001010100000011100011001010000000000000100101100000011000100000000000100010000000001010000001010 that should give the hex below.
// let str = '40404040401A2C2A071940012C0C400440140A'; // Replace with your Unicode string



// let payload =  "40404040401a2c2a071940012c0c400440140a"
// 40404040401A2C2A071940012C0C400440140A
// 40404040401a2c2a7194012cc4044014
// console.log(decodePayload(payload))

// Test the function with the given payload
// const hexPayload = "400656C24FE2CC1F050C02092C55C014030C3C";
// 400656424F624C1F050C02092C554014030C3C


// converting to chars and then match it with hex value




// 40404040401A2C2A071940012C0C40044014
// 40404040401A2C2A071940012C0C400440140A