int ENA = 2;
int IN1 = 4;  // Motor input 1
int IN2 = 5;  // Motor input 2

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);


}

void loop() {
  digitalWrite(ENA, HIGH);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  Serial.println("Turning motor forward...");
}
