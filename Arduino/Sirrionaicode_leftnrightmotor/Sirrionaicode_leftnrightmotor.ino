#include <QTRSensors.h>
#include <PID_v1.h>

// QTR-8RC sensor configuration
const uint8_t SensorCount = 8;
QTRSensors qtr;
uint16_t sensorValues[SensorCount];

// PID configuration
const int PIN_MOTOR_LEFT = 12;
const int PIN_MOTOR_RIGHT = 13;

// Define Variables we'll be connecting to
double Setpoint, Input, Output;
const double MIN_SPEED = 0;
const double MAX_SPEED = 150;
const double TURN_THRESHOLD_LEFT = 1000;
const double TURN_THRESHOLD_RIGHT = 4000;
const double TURN_ADJUSTMENT = 20;

// Specify the links and initial tuning parameters
const double Kp = 0.038, Ki = 5, Kd = 0.38;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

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
  myPID.SetMode(AUTOMATIC);
}

void loop() {
  // Read calibrated sensor values and obtain a measure of the line position
  uint16_t position = qtr.readLineBlack(sensorValues);

  // Calculate the PID input based on the line position
  Input = position;

  // Compute PID outputs
  myPID.Compute();
  Output = constrain(Output, MIN_SPEED, MAX_SPEED); // Limit output to MIN_SPEED-MAX_SPEED range

  // Calculate motor outputs based on PID output
  int motorSpeed = map(Output, 0, 255, MIN_SPEED, MAX_SPEED);
  int motorSpeedLeft = motorSpeed;
  int motorSpeedRight = motorSpeed;

  // Adjust motor speeds based on line position
  if (position < TURN_THRESHOLD_LEFT) {
    motorSpeedLeft = motorSpeed + TURN_ADJUSTMENT;
    motorSpeedRight = motorSpeed - TURN_ADJUSTMENT;
  } else if (position > TURN_THRESHOLD_RIGHT) {
    motorSpeedLeft = motorSpeed - TURN_ADJUSTMENT;
    motorSpeedRight = motorSpeed + TURN_ADJUSTMENT;
  }

  // Limit motor speeds to MIN_SPEED-MAX_SPEED range
  motorSpeedLeft = constrain(motorSpeedLeft, MIN_SPEED, MAX_SPEED);
  motorSpeedRight = constrain(motorSpeedRight, MIN_SPEED, MAX_SPEED);

  // Write motor outputs
  analogWrite(PIN_MOTOR_LEFT, motorSpeedLeft);
  analogWrite(PIN_MOTOR_RIGHT, motorSpeedRight);

  // Print PID values
  Serial.print("Setpoint: ");
  Serial.print(Setpoint);
  Serial.print(" | Input Value: ");
  Serial.print(Input);
  Serial.print(" Left Motor Speed: ");
  Serial.print(motorSpeedLeft);
  Serial.print(" Right Motor Speed: ");
  Serial.println(motorSpeedRight);
  delay(50);
}