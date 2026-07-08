#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2       
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  Serial.begin(9600);
  Serial.println("System Initializing...");
  
  dht.begin();

  lcd.init();          
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("Sensor Loading");
  delay(2000); 
  lcd.clear();
}
void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); 

  // If the screen is showing gibberish, 
  // sometimes a manual clear helps reset the cursor logic.
  if (isnan(h) || isnan(t)) {
    lcd.clear(); 
    lcd.print("Sensor Error");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print((int)t);
    lcd.print((char)223);
    lcd.print("C   ");

    lcd.setCursor(0, 1);
    lcd.print("Hum:  ");
    lcd.print((int)h);
    lcd.print("%   ");
  }
  
  delay(2000); 
}