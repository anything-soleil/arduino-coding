#include <Wire.h>
#include <ZumoShield.h>

ZumoBuzzer buzzer;
ZumoReflectanceSensorArray reflectanceSensors;
ZumoMotors motors;
Pushbutton button(ZUMO_BUTTON);

int lastError = 0;
int integral = 0;  // Variable to store the integral term

// This is the maximum speed the motors will be allowed to turn.
// (400 lets the motors go at top speed; decrease to impose a speed limit)
const int MAX_SPEED = 400;

// PID constants - tune these values based on trial and error
const float Kp = 1.5;  // Proportional constant
const float Ki = 0.001;  // Integral constant (start small)
const float Kd = 6;     // Derivative constant

void setup()
{
  // Play a little welcome song
  buzzer.play(">g32>>c32");

  // Initialize the reflectance sensors module
  reflectanceSensors.init();

  // Wait for the user button to be pressed and released
  button.waitForButton();

  // Turn on LED to indicate we are in calibration mode
  pinMode(13, OUTPUT);
  digitalWrite(13, HIGH);

  // Wait 1 second and then begin automatic sensor calibration
  // by rotating in place to sweep the sensors over the line
  delay(1000);
  int i;
  for (i = 0; i < 80; i++)
  {
    if ((i > 10 && i <= 30) || (i > 50 && i <= 70))
      motors.setSpeeds(-200, 200);
    else
      motors.setSpeeds(200, -200);
    
    reflectanceSensors.calibrate();
    delay(20);  // Delay for 20ms during each calibration step
  }
  motors.setSpeeds(0, 0);

  // Turn off LED to indicate we are done with calibration
  digitalWrite(13, LOW);
  buzzer.play(">g32>>c32");

  // Wait for the user button to be pressed and released
  button.waitForButton();

  // Play music and wait for it to finish before we start driving
  buzzer.play("L16 cdegreg4");
  while (buzzer.isPlaying());
}

void loop()
{
  unsigned int sensors[6];

  // Get the position of the line
  int position = reflectanceSensors.readLine(sensors);

  // Our error is how far we are from the center of the line (2500 is center)
  int error = position - 2500;

  // Update the integral term by accumulating the error
  integral += error;

  // Calculate the derivative (change in error)
  int derivative = error - lastError;

  // Calculate motor speed difference using full PID equation:
  // speedDifference = Kp * proportional + Ki * integral + Kd * derivative
  int speedDifference = (Kp * error) + (Ki * integral) + (Kd * derivative);

  // Update lastError to the current error
  lastError = error;

  // Calculate individual motor speeds
  int m1Speed = MAX_SPEED + speedDifference;
  int m2Speed = MAX_SPEED - speedDifference;

  // Constrain motor speeds to be between 0 and MAX_SPEED
  m1Speed = constrain(m1Speed, 0, MAX_SPEED);
  m2Speed = constrain(m2Speed, 0, MAX_SPEED);

  // Set motor speeds
  motors.setSpeeds(m1Speed, m2Speed);
}
