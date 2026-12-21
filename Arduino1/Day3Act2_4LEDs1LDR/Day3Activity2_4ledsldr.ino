const int led1=2;
const int led2=3;
const int led3=4;
const int led4=5;
const int button1Pin=8;
const int button2Pin=9;
const int LDRPin=A0;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(button1Pin, INPUT);
  pinMode(button2Pin, INPUT);
  pinMode(LDRPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int LDRValue=analogRead(LDRPin);
  int delayTime=LDRValue/4;
  Serial.print("LDR Value: ");
  Serial.println(LDRValue);
  
  if (digitalRead(button1Pin)==HIGH) {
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
  }
  else if (digitalRead(button2Pin)==HIGH) {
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
  }
  else{
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
  }
}
