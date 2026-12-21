int sensorPin = A0;
int sensorValue = 0;
int buttonPin = 11;
int ledPin = 10;
int buttonState=0;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  sensorValue = analogRead(sensorPin);
  Serial.print("LDR Value: ");
  Serial.println(sensorValue);
  delay(200);

  buttonState=digitalRead(buttonPin);
  Serial.print("Button State: ");
  Serial.println(buttonPin);
  delay(100);

  if (sensorValue <= 20 && buttonState == HIGH) {
    digitalWrite(LEDpin, HIGH);
  } 
  else if (sensorValue <= 20 && buttonState == LOW) {
    digitalWrite(LEDpin, LOW);
  } 
  else if (sensorValue >= 20 && buttonState == HIGH) {
    digitalWrite(LEDpin, LOW);
  } 
  else {
    digitalWrite(LEDpin, LOW);
  }
}

