#include <Arduino.h>
#include <IRremote.hpp> // Note the .hpp for version 4.x

const int RECV_PIN = 3;

void setup() {
  Serial.begin(9600);
  // Start the receiver and enable feedback LED (usually pin 13)
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK); 
  Serial.println(F("Ready to receive TV signals..."));
  pinMode(4,OUTPUT);
}

void loop() {
  if (IrReceiver.decode()) {
      // This prints the EXACT protocol (NEC, Sony, Samsung) and the HEX code
      Serial.print("Protocol: ");
      Serial.println(IrReceiver.getProtocolString());
      Serial.print("Command: 0x");
      Serial.println(IrReceiver.decodedIRData.command, HEX); 
      
      // Simple test: Press any button to toggle pin 4
      if(IrReceiver.decodedIRData.command == 0x0) { // Change 0x1 to your actual code
          digitalWrite(5, HIGH);
      }else if(IrReceiver.decodedIRData.command == 0x10){
          digitalWrite(5, LOW);
      }else if(IrReceiver.decodedIRData.command == 0x11){
        for(int i = 0; i < 200; i++) { 
          digitalWrite(4, HIGH);
          delayMicroseconds(500); 
          digitalWrite(4, LOW);
          delayMicroseconds(500);
        }
      }else if(IrReceiver.decodedIRData.command == 0x12){
          digitalWrite(4, LOW);
      }

      IrReceiver.resume(); // Enable receiving of the next value
  }
}