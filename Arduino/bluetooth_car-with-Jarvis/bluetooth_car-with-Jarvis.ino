const int motor_pins[6] = { 3, 4, 5, 6, 7, 8 };

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 6; i++) pinMode(motor_pins[i], OUTPUT);
}
void loop() {
  if (Serial.available()) 
  {
    char t = Serial.read();
    Serial.println(t);
    switch(t){
      case('F'): motor(255,255); break;
      case('B'): motor(-255,-255); break;
      case('L'): motor(-192,192); break;
      case('R'): motor(192,-192); break;
      case('G'): motor(192,255); break;
      case('H'): motor(255,192); break;
      case('I'): motor(-192,-255); break;
      case('J'): motor(-255,-192); break;
      case('S'): motor(0,0); break;
    }
  }
}

void motor(int L, int R) {
  L = constrain(L, -255, 255);
  analogWrite(motor_pins[0], abs(L));
  digitalWrite(motor_pins[1], L > 0);
  digitalWrite(motor_pins[2], L < 0);

  R = constrain(R, -255, 255);
  analogWrite(motor_pins[3], abs(R));
  digitalWrite(motor_pins[4], R > 0);
  digitalWrite(motor_pins[5], R < 0);
}
