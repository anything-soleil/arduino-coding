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

void setup()
{
  // Configure QTR sensors for both sides
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){6, 7, 9, 10, 11,12}, SensorCount);  // Left: 6, 7, 9 | Right: 10, 12, 13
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

  // Debug: print sensor values for reference (Left: 0-2, Right: 3-5)
  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }
  Serial.println();

  // Left Motor Control
  if (/*sensorValues[0] > leftBlackThreshold ||*/ sensorValues[1] > leftBlackThreshold) {
    // Left sensors detect black, stop the left motor
    analogWrite(motorPinLeft, LOW);
    Serial.print("Left motor stopped (sensors 6 or 7 detected black) | ");
  } else {
    // No black detected, move the left motor forward
    analogWrite(motorPinLeft, 100);
    Serial.print("Left motor spinning | ");
  }

  // Right Motor Control
  if (sensorValues[4] > rightBlackThreshold) {  // Sensors 12 or 13 on the right side detect black
    // Right sensors detect black, stop the right motor
    analogWrite(motorPinRight, LOW);
    Serial.print("Right motor stopped (sensors 12 or 13 detected black):  ");
  } // magstop for sharp turn  
   else {
    // No black detected, move the right motor forward
    analogWrite(motorPinRight, 100);
    Serial.print("Right motor spinning:  ");
  }

  delay(100);  // Adjust the delay as needed for your system
}
