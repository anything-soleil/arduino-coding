int in1 = 9; //initiating  in1 and 2 of the motor to PWM pins 9 and 10
int in2 = 10;
int motorspeed = 160; //setting motorspeed as fixed variable + makes it easier to change speed from one place

void setup() {
  pinMode(in1, OUTPUT); //setting pinModes
  pinMode(in2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  //Move the motor forward
  analogWrite(in1, motorspeed);
  analogWrite(in2, 0);
  Serial.println("Moving Forward");
  delay(1000); //1 second delay

  //Stop the motor
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  Serial.println("Stopped");
  delay(1000);

  //Move the motor backward
  analogWrite(in1, 0);
  analogWrite(in2, motorspeed);
  Serial.println("Moving Backward");
  delay(1000);
  
  //Stop the motor
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  Serial.println("Stopped");
  delay(1000);
}
