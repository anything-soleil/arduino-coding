#include <HCSR04.h>

int LED = 6;
HCSR04 hc(12,13); //(trig, echo)

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

/

  if (hc.dist() >= 100) {//no object
    digitalWrite(LED, LOW);
    Serial.println("No Object");
  }
 else if (hc.dist() >= 40) { //far
    digitalWrite(LED, HIGH);
    delay(1000);
    digitalWrite(LED, LOW);
    delay(1000);
    Serial.println("Far Object");
  } 
 else if (hc.dist() >= 20) { //medium
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
    Serial.println("Medium Object");
  }
 else if (hc.dist() >= 2) { //near
    digitalWrite(LED, HIGH);
    Serial.println("Near Object");
  }
}
