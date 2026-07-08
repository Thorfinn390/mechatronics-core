const int enA = 9;
const int in1 = 8;
const int in2 = 7;

const int joyY = A0; 

const int deadzone = 50; 

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  
  pinMode(joyY, INPUT);
}

void loop() {
  int joyVal = analogRead(joyY);

  if (joyVal > (512 + deadzone)) {
    int speed = map(joyVal, 512 + deadzone, 1023, 0, 255);
    
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enA, speed);
  }
  else if (joyVal < (512 - deadzone)) {
    int speed = map(joyVal, 512 - deadzone, 0, 0, 255);
    
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enA, speed);
  }
  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enA, 0);
  }
}