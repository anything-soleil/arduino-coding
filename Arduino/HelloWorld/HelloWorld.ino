int ledPin=13;
int buttonPin=2;
int buttonState=0;
int buttonPin2=7;
int buttonState2=0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  Serial.begin(9600);
}

void loop() {
  buttonState=digitalRead(buttonPin);
  buttonState2=digitalRead(buttonPin2);

Serial.print("Button1 State: ");
Serial.print(buttonState); 
Serial.print(" Button2 State: ");
Serial.println(buttonState2);
delay(50);

  if (buttonState==HIGH && buttonState2==HIGH){
    digitalWrite(ledPin, HIGH);
    delay(2000);
    digitalWrite(ledPin, LOW);
    delay(2000);
  } 
  else if (buttonState2==HIGH){
    digitalWrite(ledPin, HIGH);
    delay(1000);
    digitalWrite(ledPin, LOW);
    delay(1000);
  }
  else if (buttonState==HIGH){
    digitalWrite(ledPin, HIGH);
  }
  else {
    digitalWrite(ledPin, LOW);
  }
}
