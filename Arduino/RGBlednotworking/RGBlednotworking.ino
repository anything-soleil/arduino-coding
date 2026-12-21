const int led1 = 2;
const int led2 = 4;
const int led3 = 7;
const int delayTime=1000;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(led1, HIGH);
  delay(delayTime);
  digitalWrite(led1, LOW);

  digitalWrite(led2, HIGH);
  delay(delayTime);
  digitalWrite(led2, LOW);

  digitalWrite(led3, HIGH);
  delay(delayTime);
  digitalWrite(led3, LOW);
}
