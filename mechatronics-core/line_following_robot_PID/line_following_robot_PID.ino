// --- PIN ASSIGNMENT ---
const int enA = 9; const int in1 = 8; const int in2 = 7; 
const int enB = 3; const int in3 = 5; const int in4 = 4; 
const int sLeft = 11; const int sMid = 12; const int sRight = 10;

// --- TUNING SETTINGS ---
// Increase Kd to reduce wobbles | Decrease Kp if turns are too violent
float Kp = 70.0;    
float Kd = 35.0;    // Increased slightly to dampen the "small wobbles"
int baseSpeed = 110; 

// --- VARIABLES ---
int lastError = 0;

void setup() {
  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  pinMode(sLeft, INPUT); pinMode(sMid, INPUT); pinMode(sRight, INPUT);
  
  // High baud rate for smoother graphing
  Serial.begin(115200); 
}

void loop() {
  int L = digitalRead(sLeft);
  int M = digitalRead(sMid);
  int R = digitalRead(sRight);

  int error = 0;

  // --- ERROR MAPPING ---
  if (L == 0 && M == 1 && R == 0)      error = 0;
  else if (L == 1 && M == 1 && R == 0) error = -1;
  else if (L == 1 && M == 0 && R == 0) error = -2;
  else if (L == 0 && M == 1 && R == 1) error = 1;
  else if (L == 0 && M == 0 && R == 1) error = 2;
  else if (L == 0 && M == 0 && R == 0) {
    error = (lastError < 0) ? -3 : 3; // Keep turning in last direction
  }

  // --- PID CALCULATION ---
  int derivative = error - lastError;
  int motorSpeed = (Kp * error) + (Kd * derivative);
  lastError = error;

  // Final Wheel Speeds
  int leftSpeed  = baseSpeed - motorSpeed; 
  int rightSpeed = baseSpeed + motorSpeed;

  // --- SERIAL PLOTTER OUTPUT ---
  // Format: Name1:Value1, Name2:Value2...
  Serial.print("Error:");      Serial.print(error * 10); // Scaled for view
  Serial.print(",");
  Serial.print("Correction:"); Serial.println(motorSpeed);

  controlMotors(leftSpeed, rightSpeed);
}

// --- TANK-STEERING MOTOR CONTROL ---
void controlMotors(int left, int right) {
  // Left Motor (enA) Logic
  if (left >= 0) {
    digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  } else {
    digitalWrite(in1, LOW);  digitalWrite(in2, HIGH); // Reverse
  }

  // Right Motor (enB) Logic
  if (right >= 0) {
    digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
  } else {
    digitalWrite(in3, HIGH); digitalWrite(in4, LOW);  // Reverse
  }

  // Apply PWM with safety constraints
  analogWrite(enA, constrain(abs(left), 0, 255));
  analogWrite(enB, constrain(abs(right), 0, 255));
}