#include <QTRSensors.h>

// QTR sensor and motor setup for both sides
QTRSensors qtr;
const uint8_t SensorCount = 6;  // 3 sensors for each side (left and right)
uint16_t sensorValues[SensorCount];

// Motor control pins
const uint8_t motorPinRight = 5; // Right motor control pin
const uint8_t motorPinLeft = 3;  // Left motor control pin

// Threshold values for detecting black
const uint16_t leftBlackThreshold = 1320;  // Adjust based on calibration for left sensors
const uint16_t rightBlackThreshold = 1500; // Adjust based on calibration for right sensors

// PID gains
const float kp = 2.0;  // Proportional gain
const float ki = 0.5;  // Integral gain
const float kd = 1.0;  // Derivative gain

// PID variables
float error = 0.0;
float previousError = 0.0;
float integral = 0.0;
float derivative = 0.0;
float pidOutput = 0.0;

void setup()
{
  // Configure QTR sensors for both sides
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){6, 7, 9, 10, 11, 12}, SensorCount);  // Left: 6, 7, 9 | Right: 10, 12, 13
  qtr.setEmitterPin(13);

  // Set motor pins
  pinMode(motorPinRight, OUTPUT);
  pinMode(motorPinLeft, OUTPUT);

  Serial.begin(9600);
}

void loop()
 {
  // Read sensor values for both left and right sensors
  qtr.read(sensorValues);

  // Calculate the error (desired line position - current sensor readings)
  int leftSensorSum = sensorValues[0] + sensorValues[1] + sensorValues[2];
  int rightSensorSum = sensorValues[3] + sensorValues[4] + sensorValues[5];
  error = (leftSensorSum - rightSensorSum) / (leftSensorSum + rightSensorSum);

  // Calculate the PID output
  integral += error;
  derivative = (error - previousError) / 0.1;  // assuming a 0.1 second sampling period
  pidOutput = kp * error + ki * integral + kd * derivative;
  previousError = error;

  // Limit the PID output to prevent motor saturation
  pidOutput = constrain(pidOutput, -255, 255);

  // Control the motors based on the PID output
  analogWrite(motorPinLeft, 100 + pidOutput);
  analogWrite(motorPinRight, 100 - pidOutput);

  Serial.print("Error: ");
  Serial.print(error);
  Serial.print("\tPID Output: ");
  Serial.println(pidOutput);

  delay(100);  // Adjust the delay as needed for your system
}