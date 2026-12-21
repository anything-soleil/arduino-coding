const int led1 = 2;
const int led2 = 3;
const int led3 = 4;
const int led4 = 5;
const int LDRPin = A0;
const int LDR2Pin = 9;
const int delayTime = 500;
const int Dark1 = 80;
const int Dark2 = 80;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(LDRPin, INPUT);
  pinMode(LDR2Pin, INPUT);
  pinMode(LDRPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int LDRValue = analogRead(LDRPin);
  int LDR2Value = analogRead(LDR2Pin);
  Serial.print("LDR Value: ");
  Serial.print(LDRValue);
  Serial.print("LDR2 Value: ");
  Serial.println(LDR2Value);

  if (analogRead(LDRPin) <= Dark1) {
    digitalWrite(led1, HIGH);
    delay(delayTime);
    digitalWrite(led1, LOW);

    digitalWrite(led2, HIGH);
    delay(delayTime);
    digitalWrite(led2, LOW);

    digitalWrite(led3, HIGH);
    delay(delayTime);
    digitalWrite(led3, LOW);

    digitalWrite(led4, HIGH);
    delay(delayTime);
    digitalWrite(led4, LOW);
  } else if (analogRead(LDR2Pin) <= Dark2) {
    digitalWrite(led4, HIGH);
    delay(delayTime);
    digitalWrite(led4, LOW);

    digitalWrite(led3, HIGH);
    delay(delayTime);
    digitalWrite(led3, LOW);

    digitalWrite(led2, HIGH);
    delay(delayTime);
    digitalWrite(led2, LOW);

    digitalWrite(led1, HIGH);
    delay(delayTime);
    digitalWrite(led1, LOW);
  } else if (analogRead(LDRPin) <= Dark1 && analogRead(LDR2Pin) <= Dark2) {
    digitalWrite(led4, HIGH);
    delay(delayTime);
    digitalWrite(led4, LOW);

    digitalWrite(led3, HIGH);
    delay(delayTime);
    digitalWrite(led3, LOW);

    digitalWrite(led2, HIGH);
    delay(delayTime);
    digitalWrite(led2, LOW);

    digitalWrite(led1, HIGH);
    delay(delayTime);
    digitalWrite(led1, LOW);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
  }
}
