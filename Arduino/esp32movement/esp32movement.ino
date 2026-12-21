#define BLYNK_TEMPLATE_ID "TMPL6Kn4uMSaL"
#define BLYNK_TEMPLATE_NAME "WIFI Control Car"
#define BLYNK_AUTH_TOKEN "WFHLnNyh0bMDMDfei8H6KkNSKiYI6twe"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Define the motor pins using GPIO numbers
#define ENA 2
#define IN1 5
#define IN2 17
#define IN3 16
#define IN4 4
#define ENB 21


BlynkTimer timer;

bool forward = 0;
bool backward = 0;
bool left = 0;
bool right = 0;
int Speed = 0;

char ssid[] = "Sollas";
char pass[] = "jani1109";

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);

  // Set motor pins as outputs
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
}

BLYNK_WRITE(V0) {
  Speed = param.asInt();
}

BLYNK_WRITE(V1) {
  forward = param.asInt();
}

BLYNK_WRITE(V2) {
  backward = param.asInt();
}

BLYNK_WRITE(V3) {
  left = param.asInt();
}

BLYNK_WRITE(V4) {
  right = param.asInt();
}


void WIFIcar() {
  if (forward == 1) {
    carForward();
    Serial.println("Car moving forward");
  } else if (backward == 1) {
    carBackward();
    Serial.println("Car moving backward");
  } else if (left == 1) {
    carLeft();
    Serial.println("Car turning left");
  } else if (right == 1) {
    carRight();
    Serial.println("Car turning right");
  } else {
    carStop();
    Serial.println("Car stopped");
  }
}

void loop() {
  Blynk.run(); // Run Blynk library
  WIFIcar();
}

/************** Motor movement functions *****************/
void carForward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carBackward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carLeft() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carRight() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}