#define BLYNK_TEMPLATE_ID "TMPL6pYar9NUf"
#define BLYNK_TEMPLATE_NAME "RC DC Motor test"
#define BLYNK_AUTH_TOKEN "KxfBK1TKsGnXCLefPS83MKxoMgAHZSwm"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Sollas";
char pass[] = "jani1109";

// Motor pins (example: L298N or L293D)
int IN1 = 4;
int IN2 = 5;
int IN3 = 12;
int IN4 = 13;

// Button states
bool forward = false, backward = false, left = false, right = false;

BLYNK_WRITE(V1) { forward  = param.asInt(); Serial.print("Forward: ");  Serial.println(forward); }
BLYNK_WRITE(V2) { backward = param.asInt(); Serial.print("Backward: "); Serial.println(backward); }
BLYNK_WRITE(V3) { left     = param.asInt(); Serial.print("Left: ");     Serial.println(left); }
BLYNK_WRITE(V4) { right    = param.asInt(); Serial.print("Right: ");    Serial.println(right); }

void moveStop() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  Serial.println("STOP");
}

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  Serial.println("FORWARD");
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  Serial.println("BACKWARD");
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  Serial.println("LEFT");
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  Serial.println("RIGHT");
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  moveStop();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 8080);
}

void loop() {
  Blynk.run();

  // // Combine button states
  // if (forward && !backward) {
  //   moveForward();
  // } 
  // else if (backward && !forward) {
  //   moveBackward();
  // } 
  // else if (left) {
  //   turnLeft();
  // } 
  // else if (right) {
  //   turnRight();
  // } 
  // else {
  //   moveStop();
  // }
}
