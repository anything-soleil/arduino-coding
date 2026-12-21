int soundPin=2;
int sensorValue=0;
int buzzerPin=13;

void setup() {
  pinMode(soundPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue=digitalRead(soundPin);
  Serial.print("Sensor Value: ");
  Serial.print(sensorValue);
  
  if (sensorValue==1) {
    digitalWrite(buzzerPin, HIGH);
    Serial.println(" Sound Detected");
    delay(2000);
  }
  else {
    digitalWrite(buzzerPin, LOW);
    Serial.println(" No Sounds Detected");
  }
  delay(20);
}