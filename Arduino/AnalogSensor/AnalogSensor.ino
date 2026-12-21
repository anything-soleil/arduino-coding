int ledPin=13;
int ldrPin=A0;
int sensorValue=0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(ldrPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue=analogRead(ldrPin);
  
Serial.print("LDR Value: ");
Serial.println(sensorValue); 
delay(50);

if (sensorValue<=50){
    digitalWrite(ledPin, HIGH);
  }
  else {
    digitalWrite(ledPin, LOW);
  }
}
