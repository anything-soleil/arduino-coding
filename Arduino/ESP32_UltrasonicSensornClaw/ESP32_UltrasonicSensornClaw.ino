//Blynk implementationing
#define BLYNK_TEMPLATE_ID "TMPL6JlxArvO8"
#define BLYNK_TEMPLATE_NAME "Robot Arm"
#define BLYNK_AUTH_TOKEN "ei1J0bO5SdGdDK774q1LUWbfY7XZk47D"

#define TRIG 26
#define ECHO 25

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Sollas";
char pass[] = "jani1109";

BlynkTimer timer;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);
}

void loop() {
  // Send 10us pulse to trigger
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Read echo time
  long duration = pulseIn(ECHO, HIGH);

  // Convert to distance (cm)
  float distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  Blynk.virtualWrite(V8, distance);

  delay(500);
}