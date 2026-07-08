#define BUZZER_PIN 1 // Connect buzzer (+) to Pin 1, (-) to GND

// Frequencies
#define NOTE_C4  262
#define NOTE_G4  392
#define NOTE_F4  349
#define NOTE_E4  330
#define NOTE_D4  294
#define NOTE_C5  523
#define NOTE_G5  784
#define NOTE_A4  440
#define NOTE_B4  494

// Melody notes followed by duration: 
// 4 = quarter note, 8 = eighth note, 2 = half note
int melody[] = {
  NOTE_C4, 4, NOTE_G4, 4, 
  NOTE_F4, 8, NOTE_E4, 8, NOTE_D4, 8, NOTE_C5, 2, NOTE_G4, 4, 
  NOTE_F4, 8, NOTE_E4, 8, NOTE_D4, 8, NOTE_C5, 2, NOTE_G4, 4, 
  NOTE_F4, 8, NOTE_E4, 8, NOTE_F4, 8, NOTE_D4, 2
};

int notesCount = sizeof(melody) / sizeof(melody[0]);

void setup() {
  
}

void loop() {
  for (int i = 0; i < notesCount; i += 2) {
    // Calculate the duration of each note
    int noteDuration = 1000 / melody[i+1];
    
    tone(BUZZER_PIN, melody[i], noteDuration);

    // To distinguish the notes, set a minimum time between them.
    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    
    // Stop the tone playing before the next note
    noTone(BUZZER_PIN);
  }
}