#include "SevSeg.h"

SevSeg sevseg; // Initiate a seven segment controller object

unsigned long lastUpdate = 0;
int hours = 15;
int minutes = 39;

void setup() {
  byte numDigits = 4;
  byte digitPins[] = {10, 11, 12, 13}; // D1, D2, D3, D4
  byte segmentPins[] = {2, 3, 4, 5, 6, 7, 8, 9}; // A, B, C, D, E, F, G, DP
  
  bool resistorsOnSegments = true; // Set to true if you added resistors
  byte hardwareConfig = COMMON_CATHODE; // Your 5461AS-1 type
  
  // Initialize the display
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments);
  sevseg.setBrightness(30); 
}

void loop() {
  // Logic: Update the time every 60 seconds
  if (millis() - lastUpdate >= 60000) {
    lastUpdate = millis();
    minutes++;
    if (minutes >= 60) {
      minutes = 0;
      hours++;
      if (hours > 12) hours = 1;
    }
  }

  // Combine hours and minutes into a 4-digit number (e.g., 1205)
  int displayTime = (hours * 100) + minutes;

  // Tell the library what to show
  // (Number, decimal position, is string?)
  sevseg.setNumber(displayTime, 0); 

  // This must run constantly to keep the display blinking
  sevseg.refreshDisplay(); 
}