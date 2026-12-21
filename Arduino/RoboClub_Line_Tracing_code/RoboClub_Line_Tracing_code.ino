#define LT 9 // Line tracing sensor pin

void setup() {
  Serial.begin(9600);
  pinMode(LT, INPUT);
}

void loop() {
  int lineTracing = digitalRead(LT);  

  Serial.print("Line Tracing: ");
  Serial.println(lineTracing);        

  delay(200);
}
