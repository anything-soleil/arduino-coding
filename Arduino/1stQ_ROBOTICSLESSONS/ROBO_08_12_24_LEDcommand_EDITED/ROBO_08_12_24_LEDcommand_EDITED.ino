int LED = 13;
int DEL = 2000;

void setup() {
  pinMode(LED, OUTPUT);
  
  Serial.begin(9600);   
}

void loop() {
  if (Serial.available()) {
    String ch;
    ch = Serial.readString(); 
    ch.trim();
    if (ch == "on" || ch == "ON") {
      digitalWrite(LED, HIGH);
      Serial.println("Turning LED on.");
    }
    else if (ch == "off" || ch == "OFF") {
      digitalWrite(LED, LOW);
      Serial.println("Turning LED off.");
    }
    else {
      Serial.println("Incorrect command sent.");
      delay(1000);
    }
  }
  Serial.println("Awaiting your command...");
  delay(1000);
}  
