var lookup = {
  0: "0000",
  1: "0001",
  2: "0010",
  3: "0011",
  4: "0100",
  5: "0101",
  6: "0110",
  7: "0111",
  8: "1000",
  9: "1001",
  a: "1010",
  b: "1011",
  c: "1100",
  d: "1101",
  e: "1110",
  f: "1111",
  A: "1010",
  B: "1011",
  C: "1100",
  D: "1101",
  E: "1110",
  F: "1111",
};

function hexToBinary(s) {
  var ret = "";
  for (var i = 0, len = s.length; i < len; i++) {
    ret += lookup[s[i]];
  }
  return ret;
}

function decodePayload(payload) {
  console.log(payload);

  // Placeholder object for the decoded metrics
  const decodedMetrics = {
    gForce: parseInt(payload.substring(0, 3), 2),
    IMEI: parseInt(payload.substring(3, 53), 2),
    date: {
      day: parseInt(payload.substring(53, 58), 2),
      month: parseInt(payload.substring(58, 62), 2),
      year: parseInt(payload.substring(62, 69), 2),
    },
    time: {
      hour: parseInt(payload.substring(69, 74), 2),
      minute: parseInt(payload.substring(74, 80), 2),
      second: parseInt(payload.substring(80, 86), 2),
    },
    battery: parseInt(payload.substring(86, 93), 2),
    light: parseInt(payload.substring(93, 97), 2),
    temperature: parseInt(payload.substring(97, 105), 2),
    humidity: parseInt(payload.substring(105, 112), 2),
  };

  return decodedMetrics;
}

let hexPayload = "e4ff27effb1df33f01549d4f8538";

var reversedHexPayload = hexPayload
  .match(/[a-fA-F0-9]{2}/g)
  .reverse()
  .join("");

console.log(reversedHexPayload);

let decodedPayload = decodePayload(hexToBinary(reversedHexPayload));

console.log(decodedPayload);

// Results in:

//0011100010000101010011111001110101010100000000010011111111110011000111011111101111101111001001111111111111100100
//{
//  gForce: 1,
//  IMEI: 862747053686823,
//  date: { day: 31, month: 12, year: 99 },
//  time: { hour: 23, minute: 59, second: 59 },
//  battery: 100,
//  light: 15,
//  temperature: 255,
//  humidity: 100
//}
