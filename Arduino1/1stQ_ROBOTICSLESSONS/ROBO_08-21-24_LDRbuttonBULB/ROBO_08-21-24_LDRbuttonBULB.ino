const int LED = 13;
int DEL = 100;
int Button = 8;
int LDR = A0;
int Bulb = 9;


void setup() {
  pinMode(LDR,INPUT);
  pinMode(Button,INPUT);
  pinMode(Bulb,OUTPUT);
  
  Serial.begin(9600);
}

void loop () {
  /*Serial.print("Button Value: ");
  Serial.println(digitalRead(Button));
  Serial.print("LDR Value: ");
  Serial.println(analogRead(LDR));

  if (analogRead(LDR) <= 150 || digitalRead(Button) == 1) {
    digitalWrite(Bulb, LOW);
  } else {
    digitalWrite(Bulb, HIGH);
  } */

  if (analogRead(LDR) <= 280 || digitalRead(Button) == 1) {
    Serial.print("Button Value: ");
    Serial.println(digitalRead(Button));
    digitalWrite(Bulb, LOW);
  } 
  else {
    Serial.print("Button Value: ");
    Serial.println(digitalRead(Button));
    digitalWrite(Bulb, HIGH);
  }
}
