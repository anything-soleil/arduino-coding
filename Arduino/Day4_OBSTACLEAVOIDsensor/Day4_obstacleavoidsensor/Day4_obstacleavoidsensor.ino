int obstaclePin = 2;
int sensorValue = 0;

void setup() {
  pinMode(obstaclePin, INPUT);
  Serial.begin(9600);
}

void loop() {
  sensorValue = digitalRead(obstaclePin);

  if (sensorValue == 0) {
    Serial.print("Obstacle Detected: ");
    Serial.println(sensorValue);
    delay(100);
  } else {
    Serial.print("No Obstacle Detected: ");
    Serial.println(sensorValue);
    delay(100);
  }
}