#include <QTRSensors.h>

// QTR sensor and motor setup
QTRSensors qtrLeft, qtrRight;
const uint8_t LeftSensorCount = 3;  // 3 sensors for the left side
const uint8_t RightSensorCount = 3;  // 3 sensors for the right side
uint16_t sensorValuesLeft[LeftSensorCount];
uint16_t sensorValuesRight[RightSensorCount];

// Motor control pins
const uint8_t motorPinLeft = 3;   // Left motor control pin (PWM pin)
const uint8_t motorPinRight = 5;  // Right motor control pin (PWM pin)

// Sensor pins
const uint8_t leftSensor1 = 6;
const uint8_t leftSensor2 = 7;
const uint8_t leftSensor3 = 9;
const uint8_t rightSensor1 = 10;
const uint8_t rightSensor2 = 11;
const uint8_t rightSensor3 = 12;

// Variable to remember the last direction: 1 for right turn, -1 for left turn
int lastTurnDirection = 0;

// PID constants and variables
float Kp = 0.4, Ki = 0, Kd = 0.15;  // Adjusted values
float previousError = 0, integral = 0;

// Variables to store motor speeds
int leftMotorSpeed = 0;
int rightMotorSpeed = 0;

void setup() {
  // Configure left QTR sensors
  qtrLeft.setTypeRC();
  qtrLeft.setSensorPins((const uint8_t[]){leftSensor1, leftSensor2, leftSensor3}, LeftSensorCount);  // Left sensors

  // Configure right QTR sensors
  qtrRight.setTypeRC();
  qtrRight.setSensorPins((const uint8_t[]){rightSensor1, rightSensor2, rightSensor3}, RightSensorCount);  // Right sensors

  // Set motor pins
  pinMode(motorPinLeft, OUTPUT);
  pinMode(motorPinRight, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Read sensor values for left and right
  qtrLeft.read(sensorValuesLeft);
  qtrRight.read(sensorValuesRight);

  // Calculate the average sensor values for left and right
  uint16_t avgSensorValueLeft = (sensorValuesLeft[0] + sensorValuesLeft[1] + sensorValuesLeft[2]) / LeftSensorCount;
  uint16_t avgSensorValueRight = (sensorValuesRight[0] + sensorValuesRight[1] + sensorValuesRight[2]) / RightSensorCount;

  // Line detection logic
  if (avgSensorValueLeft > 285) {  // Average left sensors detect black
    analogWrite(motorPinLeft, LOW);  // Stop left motor
    lastTurnDirection = -1;  // Remember left turn
    leftMotorSpeed = 0;
  } else if (avgSensorValueRight > 340) {  // Average right sensors detect black
    analogWrite(motorPinRight, LOW);  // Stop right motor
    lastTurnDirection = 1;  // Remember right turn
    rightMotorSpeed = 0;
  } else {
    // If no black line is detected, use PID to control motors
    float error = avgSensorValueRight - avgSensorValueLeft;  // Calculate the error
    float pidValue = calculatePID(error);  // Get the PID value
    controlMotorsPID(pidValue);  // Adjust motor speeds based on PID value
  }

  // Organize the Serial Monitor Output
  Serial.print("Left Avg: ");
  Serial.print(avgSensorValueLeft);
  Serial.print(" | Right Avg: ");
  Serial.print(avgSensorValueRight);
  Serial.print(" | Last Turn: ");
  if (lastTurnDirection == -1) {
    Serial.print("Left");
  } else if (lastTurnDirection == 1) {
    Serial.print("Right");
  } else {
    Serial.print("None");
  }
  Serial.print(" | PID Error: ");
  Serial.print(previousError);
  Serial.print(" | Left Motor Speed: ");
  Serial.print(leftMotorSpeed);
  Serial.print(" | Right Motor Speed: ");
  Serial.println(rightMotorSpeed);

  delay(50);  // Adjust the delay as needed for your system
}

float calculatePID(float error) {
  float P = error;
  integral += error;
  float I = integral;
  float D = error - previousError;

  previousError = error;

  // Compute the PID output
  return Kp * P + Ki * I + Kd * D;
}

void controlMotorsPID(float pidValue) {
  // Lowered base motor speed
  int baseSpeed = 100;

  // Calculate motor speeds based on PID value
  leftMotorSpeed = baseSpeed - pidValue;
  rightMotorSpeed = baseSpeed + pidValue;

  // Constrain motor speeds to valid range for PWM (0-255)
  leftMotorSpeed = constrain(leftMotorSpeed, 0, 100);
  rightMotorSpeed = constrain(rightMotorSpeed, 0, 100);

  // Move the motors
  analogWrite(motorPinLeft, leftMotorSpeed);
  analogWrite(motorPinRight, rightMotorSpeed);
}