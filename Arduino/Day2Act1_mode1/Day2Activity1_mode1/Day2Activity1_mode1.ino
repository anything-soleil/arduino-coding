int led1=8;
int led2=12;
int led3=13;
int buttonPin=2;
int buttonState=0;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(buttonPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  buttonState=digitalRead(buttonPin);

Serial.print("Button State: ");
Serial.println(buttonState); 
delay(50);

  if (buttonState==HIGH) {
   for (int i=0; i<5; i++) {
      LEDSequence();
    }
  } 
}

void LEDSequence() {//runs the LED sequence
  digitalWrite(led1, HIGH);
  delay(500);
  digitalWrite(led1, LOW);
    
  digitalWrite(led2, HIGH);
  delay(500);
  digitalWrite(led2, LOW);

  digitalWrite(led3, HIGH);
  delay(500);
  digitalWrite(led3, LOW);

  Serial.println("LEDSequence");
}
