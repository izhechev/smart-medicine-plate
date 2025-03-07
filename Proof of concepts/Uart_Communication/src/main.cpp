#include <Arduino.h>
#define RXD2 16
#define TXD2 17

String AtCommand;

void setup() 
{
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, RXD2, TXD2);
}

void loop() 
{
  while (Serial1.available() > 0) 
  {
    Serial.print(char(Serial1.read()));
  }
  
  while(Serial.available() > 0)
  {  
    char get = char(Serial.read());
    Serial.print(get);
    AtCommand += get;
    if(get == '\r'){
      Serial.print('\n');
      Serial1.print(AtCommand);
      AtCommand = "";
    }
  }
}
