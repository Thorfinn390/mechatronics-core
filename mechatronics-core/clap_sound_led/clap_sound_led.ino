const int sensorPin = 2;  // DO pin of SY-M213
const int ledPin = 7;    // LED pin

bool ledState = LOW;      // Keeps track of whether light is ON or OFF
int lastStatus = LOW;     // Previous status of the sensor

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int sensorValue = digitalRead(sensorPin);

  // If the sensor detects a sound (goes HIGH)
  if (sensorValue == HIGH && lastStatus == LOW) {
    ledState = !ledState;         // Switch the state
    digitalWrite(ledPin, ledState);
    delay(100);                   // Simple debounce to avoid flickering
  }
  
  lastStatus = sensorValue;
}