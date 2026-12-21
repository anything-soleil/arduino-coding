#include <QTRSensors.h>
#include <PID_v1.h>

// QTR-8RC sensor configuration
QTRSensors qtr;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

// PID configuration
#define PIN_OUTPUT1 13
#define PIN_OUTPUT2 12

// Define Variables we'll be connecting to
double Setpoint, Input, Output;
double Setpoint1, Output1;
double Setpoint2, Output2;

// Specify the links and initial tuning parameters
double Kp = 0.038, Ki = 5, Kd = 0.38;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);
PID myPID1(&Input, &Output1, &Setpoint1, Kp, Ki, Kd, DIRECT);
PID myPID2(&Input, &Output2, &Setpoint2, Kp, Ki, Kd, DIRECT);

void setup() {
  Serial.begin(9600);

  // Configure the QTR-8RC sensor
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){3, 4, 5, 6, 7, 8, 9, 10}, SensorCount);

  delay(500);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // turn on Arduino's LED to indicate we are in calibration mode

  // 2.5 ms RC read timeout (default) * 10 reads per calibrate() call
  // = ~25 ms per calibrate() call.
  // Call calibrate() 400 times to make calibration take about 10 seconds.
  for (uint16_t i = 0; i < 400; i++) {
    qtr.calibrate();
  }
  digitalWrite(LED_BUILTIN, LOW); // turn off Arduino's LED to indicate we are through with calibration

  // Print the calibration minimum values measured when emitters were on
  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(qtr.calibrationOn.minimum[i]);
    Serial.print(' ');
  }
  Serial.println();

  // Print the calibration maximum values measured when emitters were on
  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(qtr.calibrationOn.maximum[i]);
    Serial.print(' ');
  }
  Serial.println();
  Serial.println();
  delay(1000);

  // Initialize PID variables
  Setpoint = 3500; // Adjust this value based on your line position
  Setpoint1 = 0;
  Setpoint2 = 0;
  myPID.SetMode(AUTOMATIC);
  myPID1.SetMode(AUTOMATIC);
  myPID2.SetMode(AUTOMATIC);
}

void loop() {
  // Read calibrated sensor values and obtain a measure of the line position
  uint16_t position = qtr.readLineBlack(sensorValues);

  // Calculate the PID input based on the line position
  Input = position;

  // Compute PID outputs
  myPID.Compute();
  Output = constrain(Output, 0, 255); // Limit output to 0-255 range

  // Calculate motor outputs based on PID output
  int motorSpeed = map(Output, 0, 255, 0, 255);
  int motorSpeed1 = motorSpeed;
  int motorSpeed2 = motorSpeed;

  // Adjust motor speeds based on line position
  if (position < 2000) {
    motorSpeed1 = motorSpeed + 20;
    motorSpeed2 = motorSpeed - 20;
  } else if (position > 6000) {
    motorSpeed1 = motorSpeed - 20;
    motorSpeed2 = motorSpeed + 20;
  }

  // Limit motor speeds to 0-255 range
  motorSpeed1 = constrain(motorSpeed1, 0, 255);
  motorSpeed2 = constrain(motorSpeed2, 0, 255);

  // Write motor outputs
  analogWrite(PIN_OUTPUT1, motorSpeed1);
  analogWrite(PIN_OUTPUT2, motorSpeed2);

  // Print PID values
  Serial.print("Setpoint: ");
  Serial.print(Setpoint);
  Serial.print(" | Input Value: ");
  Serial.print(Input);
  Serial.print(" Output Value: ");
  Serial.println(Output);
  delay(50);
}