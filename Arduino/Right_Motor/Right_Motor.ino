//Right Motor:
#include <QTRSensors.h>

// QTR sensor and motor setup
QTRSensors qtr;
const uint8_t SensorCount = 3;  // Only 3 sensors for right
uint16_t sensorValues[SensorCount];

// Motor control pin
const uint8_t motorPinRight = 5;  // Right motor control pin

void setup()
{
  // Configure QTR sensors
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){10, 11, 12}, SensorCount);  // Only right sensors (10, 12, 13)
  qtr.setEmitterPin(13);

  // Set motor pin
  pinMode(motorPinRight, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
  // Read sensor values for right sensors
  qtr.read(sensorValues);

  // Debug: print sensor values for reference
  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }
  Serial.print(" | ");

  // Detect black (low value) on sensors 11 and 12 (which are normally on white)
  if (sensorValues[1] > 1200 || sensorValues[2] > 1500) {  // If sensors 11 or 12 detect black (low values)
    // Sensor 12 or 13 detects black, stop the right motor
    analogWrite(motorPinRight, LOW);
    Serial.println("Right motor stopped (sensors 11 or 12 detected black)");
  } 
  else {
    // No black detected, move the right motor forward
    analogWrite(motorPinRight, 100);
    Serial.println("Right motor spinning");
  }

  delay(100);  // Adjust the delay as needed for your system
}