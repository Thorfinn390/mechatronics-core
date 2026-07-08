// --- PIN ASSIGNMENT ---
const int enA = 9; const int in1 = 8; const int in2 = 7; 
const int enB = 3; const int in3 = 5; const int in4 = 4; 
const int sLeft = 11; const int sMid = 12; const int sRight = 10;

// --- TUNING SETTINGS ---
int baseSpeed = 140;    // Speed for straight line
int turnSpeed = 150;    // Slightly more power for turns to overcome friction
int slowWheel = 110;     // The speed of the inner wheel during a turn
int lastDirection = 0;  // 0 = Straight, 1 = Left, 2 = Right

void setup() {
  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  pinMode(sLeft, INPUT); pinMode(sMid, INPUT); pinMode(sRight, INPUT);
  Serial.begin(9600);
}
void loop() {
  int L = digitalRead(sLeft);
  int M = digitalRead(sMid);
  int R = digitalRead(sRight);

  // If Middle is ON, always prioritize moving forward
  if (M == 1) { 
    moveForward();
  } 
  // If we lost the middle, but the Left is on, lean Left
  else if (L == 1) { 
    lastDirection = 1; 
    smoothLeft();
  } 
  // If we lost the middle, but the Right is on, lean Right
  else if (R == 1) { 
    lastDirection = 2; 
    smoothRight();
  } 
  // If the line is totally gone, use the memory to pivot
  else { 
    if (lastDirection == 1) pivotLeft();
    else if (lastDirection == 2) pivotRight();
    else stopMotors();
  }
}
// --- MOVEMENT FUNCTIONS ---

void moveForward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(enA, baseSpeed); analogWrite(enB, baseSpeed);
}

void smoothLeft() {
  // Right wheel full, Left wheel slow (Arced turn)
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(enA, slowWheel); analogWrite(enB, turnSpeed);
}

void smoothRight() {
  // Left wheel full, Right wheel slow (Arced turn)
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(enA, turnSpeed); analogWrite(enB, slowWheel);
}

void pivotLeft() {
  // Sharp pivot if line is totally lost to the left
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  analogWrite(enA, turnSpeed); analogWrite(enB, turnSpeed);
}

void pivotRight() {
  // Sharp pivot if line is totally lost to the right
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH); 
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  analogWrite(enA, turnSpeed); analogWrite(enB, turnSpeed);
}

void stopMotors() {
  analogWrite(enA, 0); analogWrite(enB, 0);
}