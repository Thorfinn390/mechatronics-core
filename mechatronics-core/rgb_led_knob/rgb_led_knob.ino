int potValue=0;
int redPin = 8;
int bluePin= 7;
int greenPin=9;
void setup() {
  
  pinMode(bluePin,OUTPUT);
  pinMode(redPin,OUTPUT);
  pinMode(greenPin,OUTPUT);
  Serial.begin(9600);
}

void loop() {

  potValue = analogRead(A0);

  analogWrite(bluePin,potValue/4);
  analogWrite(redPin,200);
  analogWrite(greenPin,255);

   
  Serial.println(potValue/4);      
}
