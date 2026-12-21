#define BLYNK_TEMPLATE_ID "TMPL6pYar9NUf"
#define BLYNK_TEMPLATE_NAME "RC DC Motor test"
#define BLYNK_AUTH_TOKEN "KxfBK1TKsGnXCLefPS83MKxoMgAHZSwm"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Sollas";
char pass[] = "jani1109";

int IN1 = 4;   // Motor A forward
int IN2 = 5;   // Motor A backward
int IN3 = 13;  // Motor B forward
int IN4 = 12;  // Motor B backward

// Forward
BLYNK_WRITE(V1) {
  int state = param.asInt();
  if (state == 1) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else { // stop
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

// Backward
BLYNK_WRITE(V2) {
  int state = param.asInt();
  if (state == 1) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

// Left
BLYNK_WRITE(V3) {
  int state = param.asInt();
  if (state == 1) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);  // Left motor backward
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);   // Right motor forward
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

// Right
BLYNK_WRITE(V4) {
  int state = param.asInt();
  if (state == 1) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);   // Left motor forward
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);  // Right motor backward
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 8080);
}

void loop() {
  Blynk.run();
}
