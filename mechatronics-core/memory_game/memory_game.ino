#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 350
#define NOTE_G4 392

const int BUZZER_PIN = 2;
const int ledPins[] = {3, 4, 5, 6, 7};    // Pins for LEDs
const int buttonPins[] = {8, 9, 10, 11, 12}; // Pins for Buttons
const int notes[] = {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4};

int sequence[5]; // Stores the game pattern
int gameIndex = 0; // Current round number

void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  pinMode(BUZZER_PIN, OUTPUT);
  
  randomSeed(analogRead(0));
  Serial.begin(9600);
  Serial.println("Game Start! Watch the sequence...");
  delay(1000);
}

void loop() {
  // 1. ADD A NEW MOVE
  sequence[gameIndex] = random(0, 5); // Pick a random index (0 to 4)
  gameIndex++;

  // 2. SHOW THE SEQUENCE
  for (int i = 0; i < gameIndex; i++) {
    int currentLED = ledPins[sequence[i]];
    int currentNote = notes[sequence[i]];
    
    digitalWrite(currentLED, HIGH);
    tone(BUZZER_PIN, currentNote);
    delay(400); // How long the LED stays on
    digitalWrite(currentLED, LOW);
    noTone(BUZZER_PIN);
    delay(200); // Short gap between notes
  }

  // 3. GET PLAYER INPUT
  for (int i = 0; i < gameIndex; i++) {
    int expectedButton = sequence[i];
    int pressedButton = -1;

    // Wait for the player to press ANY button
    while (pressedButton == -1) {
      for (int b = 0; b < 5; b++) {
        if (digitalRead(buttonPins[b]) == LOW) {
          pressedButton = b;
          break;
        }
      }
    }

    // Feedback for the button press
    digitalWrite(ledPins[pressedButton], HIGH);
    tone(BUZZER_PIN, notes[pressedButton]);
    delay(300);
    digitalWrite(ledPins[pressedButton], LOW);
    noTone(BUZZER_PIN);

    // 4. CHECK IF CORRECT
    if (pressedButton != expectedButton) {
      Serial.println("WRONG! Game Over.");
      gameOverEffect();
      gameIndex = 0; // Reset game
      return; 
    }
    
    // Wait for button release (debounce)
    while(digitalRead(buttonPins[pressedButton]) == LOW); 
    delay(100);
  }

  Serial.println("Correct! Next round...");
  delay(2000); // Wait before the next round starts
}

void gameOverEffect() {
  tone(BUZZER_PIN, 150, 1000); // Low sad buzz
  for(int i=0; i<5; i++) digitalWrite(ledPins[i], HIGH);
  delay(1000);
  for(int i=0; i<5; i++) digitalWrite(ledPins[i], LOW);
}