int ldrPin=A0;
int in1=9;
int in2=10;
int motorspeed=160;
int sensorValue=0;

void setup(){
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(ldrPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue=analogRead(ldrPin);
  Serial.print("Sensor Reading: ");
  Serial.println(sensorValue); 

if (sensorValue<100){
 MoveForward();
  }
  else {
  StopMoving();
}

  delay(100);

  /*//Move the motor backward
  analogWrite(in1, 0);
  analogWrite(in2, motorspeed);
  delay(1000);

  //Stop the mootr
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  delay(1000);*/
}

void MoveForward(){
 //Move the motor forward
  analogWrite(in1, motorspeed);
  analogWrite(in2, 0);
}

void StopMoving(){
  //Stop the motor
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  Serial.println("Stop");
}