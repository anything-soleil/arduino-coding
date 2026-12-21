int motor1=10;
int motor2=9;
int motorspeed=160;

void setup() {
  pinMode(motor1, OUTPUT);
  pinMode(motor2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Forward();
}

void Forward() {
  digitalWrite(motor1, HIGH);
  digitalWrite(motor2, LOW);
  Serial.println("Forward");
}

void Backward() {
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, HIGH);
  Serial.println("Backward");
}

void Stop() {
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, LOW);
  Serial.println("Stop");
}