#define BLYNK_TEMPLATE_ID "TMPL6JlxArvO8"
#define BLYNK_TEMPLATE_NAME "Robot Arm"
#define BLYNK_AUTH_TOKEN "ei1J0bO5SdGdDK774q1LUWbfY7XZk47D"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// WiFi credentials
char ssid[] = "Sollas";
char pass[] = "jani1109";

Servo servo1;

int angle1 = 90;

BlynkTimer timer;

void setup() {
  Serial.begin(115200);

  // Allocate PWM timers (ESP32 requires this)
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  servo1.setPeriodHertz(50); // Standard 50 Hz
  servo1.attach(15, 500, 2500); // pin 15, MG995 pulse width range
  servo1.write(angle1);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);
}

void smoothMove(Servo &servo, int &currentAngle, int targetAngle) {
  if (currentAngle == targetAngle) return;

  int step = (targetAngle > currentAngle) ? 1 : -1;
  for (int pos = currentAngle; pos != targetAngle; pos += step) {
    servo.write(pos);
    delay(10);  // Adjust for smoothness
  }
  currentAngle = targetAngle;
}

void loop() {
BLYNK_WRITE(V0) {
  int value = param.asInt(); // 0 = OFF, 1 = ON

  if (value == 0) {
    servo1.write(0);
    Serial.println("MG995 stopped");
  } else {
    servo1.write(180);  // Stop
    Serial.println("MG995 spinning forward");
  }
}
