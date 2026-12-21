#include <HCSR04.h> //<-- download HCSR04 library for the ultrasonic sensor in the library manager
//I use Bonezegei_HCSR04 by Bonezegei (Jofel Batutay) 
//but you could also install the first result that comes up
//which is HCSR04 by Martin Sosic

HCSR04 hc(5,6); //(trig, echo) setting up pins

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.print(hc.dist()); //shows the distance being detected by the sensor
  Serial.println(" cm");
  delay(500);
}