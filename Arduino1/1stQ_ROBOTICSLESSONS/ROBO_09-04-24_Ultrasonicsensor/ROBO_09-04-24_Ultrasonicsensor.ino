int trig = 13; //Trigger
int echo = 12; // Echo
long duration1, cm1, inches1;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(9600);
}

void loop() {
  long duration1, distance1;
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  duration1 = pulseIn(echo, HIGH);
  distance1 = (duration1 / 2) / 29.1;

  Serial.print(" | Distance Front: ");
  Serial.print(distance1);
  Serial.println("cm");
}
