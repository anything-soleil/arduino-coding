#include <HCSR04.h>
HCSR04 hc(12,13);
int LED = 6;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.print("Sensor Distance: ");
  Serial.print(hc.dist());
  Serial.println("cm");
  delay(60);

  if ((hc.dist()) >=40 && (hc.dist()) <=50) {
    Blink1();
  } else if ((hc.dist()) >=20 && (hc.dist()) <=39) {
    Blink2();
  } else if ((hc.dist()) >= 1 && (hc.dist()) <=19) {
    digitalWrite(LED, HIGH);
  }
  else {
    digitalWrite(LED, LOW);
  }
}

void Blink1() {
    digitalWrite(LED, HIGH);
    delay(1000);
    digitalWrite(LED, LOW);
    delay(1000);
}

void Blink2() {
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
}