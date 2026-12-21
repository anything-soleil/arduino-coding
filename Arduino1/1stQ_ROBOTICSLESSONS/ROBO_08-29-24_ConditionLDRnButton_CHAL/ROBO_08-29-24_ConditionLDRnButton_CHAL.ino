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

void loop() { //calls from the different custom void functions that are related to the LDR sensor and the button
  ReadSensor();
  ConditionLDR(); //calls from ConditionLDR void function
  ConditionButton(); //calls from ConditionButton void function
}



void ConditionLDR() { //custom void function that reads the condition of LDR and controls bulb accordingly
  if (analogRead(LDR) <= 280) {
    Serial.print("LDR Value: ");
    Serial.println(analogRead(LDR));
    digitalWrite(Bulb, LOW);
  } 
  else {
    Serial.print("LDR Value: ");
    Serial.println(analogRead(LDR));
    digitalWrite(Bulb, HIGH);
  }
}

void ConditionButton() { //custom void function that reads the condition of BUTTON and controls bulb accordingly
 if (digitalRead(Button) == 1) {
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

void ReadSensor() { //reads LDR and prints in serial monitor
  Serial.print(" | LDR Value: ");
  Serial.println(analogRead(LDR));
}
