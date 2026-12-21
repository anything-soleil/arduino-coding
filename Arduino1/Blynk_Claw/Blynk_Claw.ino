// === BLYNK TEMPLATE CONFIG ===
#define BLYNK_TEMPLATE_ID "TMPL6JlxArvO8"
#define BLYNK_TEMPLATE_NAME "Robot Arm"
#define BLYNK_AUTH_TOKEN "ei1J0bO5SdGdDK774q1LUWbfY7XZk47D"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// WiFi credentials
char ssid[] = "Sollas";
char pass[] = "jani1109";

// Servo objects
Servo servo1, servo2, servo3, servo4;

int angle1 = 90, angle2 = 90, angle3 = 180, angle4 = 180;

BlynkTimer timer;

void setup() {
  Serial.begin(115200);
  
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  servo1.attach(15);
  servo2.attach(12);
  servo3.attach(14);
  servo4.attach(13);

  // Set all servos to neutral
  servo1.write(angle1);
  servo2.write(angle2);
  servo3.write(angle3);
  servo4.write(angle4);

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);
}


void smoothMove(Servo &servo, int &currentAngle, int targetAngle) {
  if (currentAngle == targetAngle) return;

  int step = (targetAngle > currentAngle) ? 1 : -1;
  for (int pos = currentAngle; pos != targetAngle; pos += step) {
    servo.write(pos);
    delay(10);
  }
  currentAngle = targetAngle;
}

// // Blynk controls
// BLYNK_WRITE(V0) {
//   int value = param.asInt();
//   smoothMove(servo1, angle1, value);
//   Blynk.virtualWrite(V4, angle1);
//   Serial.println(angle1);
// }

// BLYNK_WRITE(V1) {
//   int value = param.asInt();
//   smoothMove(servo2, angle2, value);
//   Blynk.virtualWrite(V5, angle2);
//   Serial.println(angle2);
// }

// BLYNK_WRITE(V2) {
//   int value = param.asInt();
//   smoothMove(servo3, angle3, value);
//   Blynk.virtualWrite(V6, angle3);
//   Serial.println(angle3);
// }

BLYNK_WRITE(V3) {
  int value = param.asInt();
  if (value < 40) {
  value = 40;
  }
  smoothMove(servo4, angle4, value);
  Blynk.virtualWrite(V7, angle4);
  Serial.println(angle4);
}
 
void loop() {
  Blynk.run();
  timer.run();
}