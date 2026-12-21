#include <HCSR04.h>

int LED1 = 6;
int LED2 = 5;
HCSR04 hc(12,13);

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.println(hc.dist());
  delay(200);

  if (hc.dist() >= 100) {//no object
    analogWrite(LED1, 0);
    analogWrite(LED2, 0);
    Serial.println("No Object");
  }
 else if (hc.dist() >= 40) { //far
    analogWrite(LED1, 255);
    analogWrite(LED2, 30);
    Serial.println("Far Object");
  } 
 else if (hc.dist() >= 20) { //medium
    analogWrite(LED1, 128);
    analogWrite(LED2, 128);
    Serial.println("Medium Object");
  }
 else if (hc.dist() >=2) { //near
    analogWrite(LED1, 30);
    analogWrite(LED2, 255);
    Serial.println("Near Object");
  }
}
