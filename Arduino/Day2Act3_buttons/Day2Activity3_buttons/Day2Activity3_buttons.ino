int buttonPin=2;
int buttonState=0;
int buttonPin2=4;
int buttonState2=0;
int in1=9;
int in2=10;
int in3=5;
int in4=6;
int motorspeed=160;
int sensorValue=0;

void setup(){
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  Serial.begin(9600);
}

void loop() {
  buttonState=digitalRead(buttonPin);
  buttonState2=digitalRead(buttonPin2);
  Serial.print("Button 1 State: ");
  Serial.print(buttonState);
  Serial.print(" | Button 2 State: ");
  Serial.println(buttonState2);
  delay(100);

if (buttonState==HIGH) {
  MoveForward();
  } 
  else if (buttonState2==HIGH) {
  MoveBackward();
  } 
  else {
  StopMoving();
  }
}

void MoveForward(){
 //Move the motor forward
  analogWrite(in1, motorspeed);
  analogWrite(in2, 0);
  analogWrite(in3, motorspeed);
  analogWrite(in4, 0);
  Serial.println("Moving forward");
}

void MoveBackward(){
   //Move the motor backward
  analogWrite(in1, 0);
  analogWrite(in2, motorspeed);
  analogWrite(in3, 0);
  analogWrite(in4, motorspeed);
  Serial.println("Moving backward");
}

void StopMoving(){
  //Stop the motor
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  analogWrite(in3, 0);
  analogWrite(in4, 0);
  Serial.println("Stop");
}