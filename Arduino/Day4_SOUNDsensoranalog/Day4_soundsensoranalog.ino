int soundPin=A0;
int sensorValue=0;

void setup() {
  pinMode(soundPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue=analogRead(soundPin);
  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);
  delay(50);
}