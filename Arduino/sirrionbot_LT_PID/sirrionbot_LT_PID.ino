#include <Wire.h>
#include <ZumoShield.h>

ZumoBuzzer buzzer;
ZumoReflectanceSensorArray reflectanceSensors;
ZumoMotors motors;
Pushbutton button(ZUMO_BUTTON);

int lastError = 0;
int integral = 0;  // Integral term for PID
const int MAX_SPEED = 400;

// PID constants
float Kp = 0.06;  // Proportional gain
float Ki = 0.0;  // Integral gain
float Kd = 4.0;  // Derivative gain

void setup()
{
  // Initialize serial communication
  Serial.begin(9600);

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

    // Since our counter runs to 80, the total delay will be
    // 80 * 20 = 1600 ms.
    delay(20);
  }
  motors.setSpeeds(0, 0);

  // Turn off LED to indicate we are through with calibration
  digitalWrite(13, LOW);
  buzzer.play(">g32>>c32");

  // Wait for the user button to be pressed and released
  button.waitForButton();

  // Play music and wait for it to finish before we start driving.
  buzzer.play("L16 cdegreg4");
  while (buzzer.isPlaying());
}

void loop()
{
  unsigned int sensors[6];

  // Get the position of the line and sensor readings
  int position = reflectanceSensors.readLine(sensors);

  // Print sensor values
  Serial.print("Sensor readings: ");
  for (int i = 0; i < 6; i++)
  {
    Serial.print(sensors[i]);
    Serial.print(" ");
  }
  Serial.println();

  // Calculate the error (how far from the center of the line)
  int error = position - 2500;

  // Calculate PID terms
  integral += error;  // Accumulate integral
  int derivative = error - lastError;  // Calculate derivative
  lastError = error;

  // PID control equation
  int speedDifference = Kp * error + Ki * integral + Kd * derivative;

  // Get motor speeds
  int m1Speed = MAX_SPEED + speedDifference;
  int m2Speed = MAX_SPEED - speedDifference;

  // Constrain motor speeds to be between 0 and MAX_SPEED
  if (m1Speed < 0) m1Speed = 0;
  if (m2Speed < 0) m2Speed = 0;
  if (m1Speed > MAX_SPEED) m1Speed = MAX_SPEED;
  if (m2Speed > MAX_SPEED) m2Speed = MAX_SPEED;

  // Set motor speeds
  motors.setSpeeds(m1Speed, m2Speed);

  // Print motor speeds and PID variables
  Serial.print("Error: ");
  Serial.print(error);
  Serial.print("  |  Left Motor: ");
  Serial.print(m1Speed);
  Serial.print("  Right Motor: ");
  Serial.print(m2Speed);
  Serial.print(" | ");

  // Small delay for readability
  delay(100);
}
