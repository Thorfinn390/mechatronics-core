#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define WATER_PIN A0
#define SOUND_ANALOG_PIN A1

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  // Header for CSV log
  Serial.println("Seconds,Temp_C,Humidity_Pct,Water_Level,Sound_Intensity");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int water = analogRead(WATER_PIN);

  int maxSound = 0;
  for(int i=0; i<500; i++) {
    int val = analogRead(SOUND_ANALOG_PIN);
    if(val > maxSound) maxSound = val;
  }

  // Log to Serial (Coolterm)
  Serial.print(millis() / 1000);
  Serial.print(",");
  Serial.print(t);
  Serial.print(",");
  Serial.print(h);
  Serial.print(",");
  Serial.print(water);
  Serial.print(",");
  Serial.println(maxSound);

  delay(1000); 
}