int LED1 = 6;

void setup() {
  pinMode(LED1, OUTPUT);
}

void loop() {
  //PWM(~): Pulse Width Modulation
  //Input Signal Value: 0-1023 (Sensors)
  //Output Signal Value: 0-255 (Actuators)
  //Min: 0, Max: 255
  //digitalWrite(LED,HIGH)
  analogWrite(LED1, 255);
  delay(1000);
  analogWrite(LED1, 200);
  delay(1000);
  analogWrite(LED1, 150);
  delay(1000);
  analogWrite(LED1, 100);
  delay(1000);
  analogWrite(LED1, 50);
  delay(1000);
  analogWrite(LED1, 10);
  delay(1000);
}
