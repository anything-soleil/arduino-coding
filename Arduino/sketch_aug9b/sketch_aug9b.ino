int LED = 13;
int DEL = 2000;

void setup() {
  pinMode(LED, OUTPUT);
  
  Serial.begin(9600); //this calls on the Serial Monitor Function   
}

void loop() {
  digitalWrite(LED, HIGH); 
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL);   
 

  digitalWrite(LED, LOW); 
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); 
  
  
}
