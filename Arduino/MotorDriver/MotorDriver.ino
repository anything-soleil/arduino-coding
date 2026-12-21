int in1=9;
int in2=10;
int motorspeed=180;

void setup(){
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  //Move the motor forward
  analogWrite(in1, motorspeed);
  analogWrite(in2, 0);
  Serial.println("Moving forward.");
  delay(1000);

  //Stop the mootr
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  delay(1000);

  //Move the motor backward
  analogWrite(in1, 0);
  analogWrite(in2, motorspeed);
  Serial.println("Moving backward.");
  delay(1000);

  //Stop the mootr
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  delay(1000);
}
  