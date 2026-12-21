int motor1 = 10;
int motor2 = 9;
int motorspeed = 160;

void setup() {
  pinMode(motor1, OUTPUT);
  pinMode(motor2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  rotate180Degrees();
  delay(1000);
}

void rotate180Degrees() {
 
 int rotationTime = 260;  // Adjust this as needed
  
  // Move forward for 180 degrees
  digitalWrite(motor1, HIGH);
  digitalWrite(motor2, LOW);
  delay(rotationTime);  // Adjust delay for the actual rotation time
  
  Stop();  // Stop after 180 degrees
  
  // Move backward to return to original position (optional)
  /*
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, HIGH);
  delay(rotationTime);  // Adjust delay for the actual rotation time
  
  Stop();  // Stop after returning to original position
  */
}

void Stop() {
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, LOW);
  Serial.println("Stop");
}
