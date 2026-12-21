//Left Motor:
#include <QTRSensors.h>

// QTR sensor and motor setup
QTRSensors qtr;
const uint8_t SensorCount = 3;  // Only 3 sensors for left
uint16_t sensorValues[SensorCount];

// Motor control pin
const uint8_t motorPinLeft = 3;  // Left motor control pin

void setup()
{
  // Configure QTR sensors
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){6, 7, 9}, SensorCount);  // Only left sensors (6, 7, 9)
  qtr.setEmitterPin(13);

  // Set motor pin
  pinMode(motorPinLeft, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
  // Read sensor values for left sensors
  qtr.read(sensorValues);

  // Debug: print sensor values for reference
  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }
  Serial.print(" | ");

  // Detect black (low value) on sensors 6 and 7 (which are normally on white)
  if (sensorValues[1] > 1320 || sensorValues[2] > 1320) {  // If sensors 6 or 7 detect black (low values)
    // Sensor 6 or 7 detects black, stop the left motor
    analogWrite(motorPinLeft, LOW);
    Serial.println("Left motor stopped (sensors 6 or 7 detected black)");
  } 
  else {
    // No black detected, move the left motor forward
    analogWrite(motorPinLeft, 100);
    Serial.println("Left motor spinning");
  }

  delay(100);  // Adjust the delay as needed for your system
}