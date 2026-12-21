#include <PID_v1.h>

#define PIN_INPUT1 A0
#define PIN_OUTPUT1 12

#define PIN_INPUT2 A1
#define PIN_OUTPUT2 4

//Define Variables we'll be connecting to
double Setpoint1, Input1, Output1;
double Setpoint2, Input2, Output2;


int SetPot = A5;

//Specify the links and initial tuning parameters
double Kp =0.038, Ki = 5, Kd = 0.38;
PID myPID1(&Input1, &Output1, &Setpoint1, Kp, Ki, Kd, DIRECT);
PID myPID2(&Input2, &Output2, &Setpoint2, Kp, Ki, Kd, DIRECT);

void setup() {
  Serial.begin(9600);

  //initialize the variables we're linked to
  Input1 = analogRead(PIN_INPUT1);
  Setpoint1 = 400;

  Input2 = analogRead(PIN_INPUT2);
  Setpoint2 = 400;

  //turn the PID on
  myPID1.SetMode(AUTOMATIC);
  myPID2.SetMode(AUTOMATIC);
}

void loop() {
  int SetPointAdjust = analogRead(A5);
  int SetPointValue = map(SetPointAdjust, 0, 1023, 0, 1002);

  Input1 = analogRead(PIN_INPUT1);
  Input2 = analogRead(PIN_INPUT2);
  myPID1.Compute();
  myPID2.Compute();

  analogWrite(PIN_OUTPUT1, Output1);
  analogWrite(PIN_OUTPUT2, Output2);

  Serial.print("Setpoint: ");
  Serial.print(SetPointValue);
  Serial.print(" | Input Value1: ");
  Serial.print(Input1);
  Serial.print(" Output Value1: ");
  Serial.print(Output1);

  Serial.print(" | Input Value2: ");
  Serial.print(Input2);
  Serial.print(" Output Value2: ");
  Serial.println(Output2);
}
