#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 350
#define NOTE_G4 392

const int BUZZER_PIN = 2;

void setup() {
  // Internal resistors forced to HIGH (5V)
  pinMode(8, INPUT_PULLUP);
  pinMode(9, INPUT_PULLUP);
  pinMode(10, INPUT_PULLUP);
  pinMode(11, INPUT_PULLUP);
  pinMode(12, INPUT_PULLUP);
  
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("System Stabilized.");
}

void loop() {
  // In INPUT_PULLUP mode, LOW means the button is pressed!
  bool b1 = (digitalRead(8) == LOW);
  bool b2 = (digitalRead(9) == LOW);
  bool b3 = (digitalRead(10) == LOW);
  bool b4 = (digitalRead(11) == LOW);
  bool b5 = (digitalRead(12) == LOW);

  if (b1) {
    tone(BUZZER_PIN, NOTE_C4);
    Serial.println("Note: C");
  } 
  else if (b2) {
    tone(BUZZER_PIN, NOTE_D4);
    Serial.println("Note: D");
  } 
  else if (b3) {
    tone(BUZZER_PIN, NOTE_E4);
    Serial.println("Note: E");
  } 
  else if (b4) {
    tone(BUZZER_PIN, NOTE_F4);
    Serial.println("Note: F");
  } 
  else if (b5) {
    tone(BUZZER_PIN, NOTE_G4);
    Serial.println("Note: G");
  } 
  else {
    noTone(BUZZER_PIN);
  }

  // This 10ms delay is the "Headache Cure"
  // It stops the Arduino from reading tiny electrical sparks (noise)
  delay(10); 
}