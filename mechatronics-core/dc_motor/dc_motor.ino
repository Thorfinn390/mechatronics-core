// Define the pins connected to the motor driver
const int IN1 = 7; // Control pin 1 for direction
const int IN2 = 6; // Control pin 2 for direction
const int ENA = 9; // Enable pin for speed control (PWM)

void setup() {
  // Set all motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
}

void loop() {
  // Spin the motor forward at full speed
  digitalWrite(IN1, HIGH); // Set direction
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);   // Set speed (0-255)
  delay(2000);             // Wait for 2 seconds

  // Stop the motor
  digitalWrite(ENA, LOW);  // Set speed to 0 (stop)
  delay(2000);             // Wait for 2 seconds

  // Spin the motor backward at full speed
  digitalWrite(IN1, LOW);  // Reverse direction
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, 255);   // Set speed
  delay(2000);             // Wait for 2 seconds

  // Stop the motor again
  digitalWrite(ENA, LOW);
  delay(2000);
}
