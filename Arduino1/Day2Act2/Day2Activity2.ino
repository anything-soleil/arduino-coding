
int ldrPin=A0;
int buttonPin=2;
int buttonState=0;
int buttonPin2=4;
int buttonState2=0;
int in1=9;
int in2=10;
int motorspeed=160;
int sensorValue=0;

void setup(){
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(ldrPin, INPUT);
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue=analogRead(ldrPin);
  buttonState=digitalRead(buttonPin);
  buttonState=digitalRead(buttonPin2);
  Serial.print("Sensor Reading: ");
  Serial.println(sensorValue); 

if (buttonState==HIGH) {
  MoveForward();
  } else {
  StopMoving() ;
}
if (buttonState2==HIGH) {
  MoveBackward();
  } else {
  StopMoving();
  }
}

void MoveForward(){
 //Move the motor forward
  analogWrite(in1, motorspeed);
  analogWrite(in2, 0);
}

void MoveBackward(){
   //Move the motor backward
  analogWrite(in1, 0);
  analogWrite(in2, motorspeed);
}

void StopMoving(){
  //Stop the motor
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  Serial.println("Stop");
}