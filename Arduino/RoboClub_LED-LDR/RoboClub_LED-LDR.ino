int LDR = A0;
int LDRValue = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  LDRValue = analogRead(LDRPin);
  Serial.print("LDR Value: ");
  Serial.println(LDRValue);
  delay(200);

  if (LDRValue <= 20) { //'20' can be changed depending on reading from serial monitor
  digitalWrite(8, HIGH);
  } else {
  digitalWrite(8, LOW);
  } 
}

