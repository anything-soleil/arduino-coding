#include <QTRSensors.h>
#include <PID_v1.h>

// Define the PID constants
const double kp = 2; // Proportional constant
const double ki = 0; // Integral constant
const double kd = 0; // Derivative constant

// Define the PID setpoint (the desired line position)
const double setpoint = 3500; // Adjust this value to change the line position

// Define the PID input and output
double input, output;

// Create a PID object
PID pid(&input, &output, &setpoint, kp, ki, kd, DIRECT);

// Define the QTR sensor object
QTRSensors qtr;

const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

void setup()
{
  // configure the sensors
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){3, 4, 5, 6, 7, 8, 9, 10}, SensorCount);
  qtr.setEmitterPin(2);

  delay(500);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // turn on Arduino's LED to indicate we are in calibration mode

  // 2.5 ms RC read timeout (default) * 10 reads per calibrate() call
  // = ~25 ms per calibrate() call.
  // Call calibrate() 400 times to make calibration take about 10 seconds.
  for (uint16_t i = 0; i < 400; i++)
  {
    qtr.calibrate();
  }
  digitalWrite(LED_BUILTIN, LOW); // turn off Arduino's LED to indicate we are through with calibration

  // print the calibration minimum values measured when emitters were on
  Serial.begin(9600);
  for (uint8_t i = 0; i < SensorCount; i++)
  {
    Serial.print(qtr.calibrationOn.minimum[i]);
    Serial.print(' ');
  }
  Serial.println();

  // print the calibration maximum values measured when emitters were on
  for (uint8_t i = 0; i < SensorCount; i++)
  {
    Serial.print(qtr.calibrationOn.maximum[i]);
    Serial.print(' ');
  }
  Serial.println();
  Serial.println();
  delay(1000);

  // Initialize the PID
  pid.SetMode(AUTOMATIC);
  pid.SetOutputLimits(-255, 255); // Set the output limits to -255 to 255
}

void loop()
{
  // read calibrated sensor values and obtain a measure of the line position
  // from 0 to 5000 (for a white line, use readLineWhite() instead)
  uint16_t position = qtr.readLineBlack(sensorValues);

  // Set the PID input to the line position
  input = position;

  // Compute the PID output
  pid.Compute();

  // Print the sensor values and the PID output
  for (uint8_t i = 0; i < SensorCount; i++)
  {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }
  Serial.print("PID Output: ");
  Serial.println(output);

  // Use the PID output to control the motors
  // For example, you can use the following code to control two motors
  // connected to pins 5 and 6
  int leftMotorSpeed = 100 + output;
  int rightMotorSpeed = 100 - output;

  // Ensure the motor speeds are within the valid range
  leftMotorSpeed = constrain(leftMotorSpeed, 0, 255);
  rightMotorSpeed = constrain(rightMotorSpeed, 0, 255);

  // Set the motor speeds
  analogWrite(5, leftMotorSpeed);
  analogWrite(6, rightMotorSpeed);

  delay(250);
}