int LED = 13;
int DEL = 1000;
int Button = 8;
int PotPin = A0;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(Button, INPUT);
  pinMode(PotPin, INPUT);
  
  Serial.begin(9600);   
}

void loop() {
  /*
  if (digitalRead(Button) == 1) {
    digitalWrite(LED, HIGH); 
    Serial.print("Button Value: ");
    Serial.println(digitalRead(Button));
  } else {
    digitalWrite(LED, LOW);
    Serial.print("Button Value: ");
    Serial.println(digitalRead(Button));
  } */

//Variable Resister AKA Potentiometer
//0-1023 Range of value provided by analog sensors in Arduino
  Serial.print("Potentiometer Value: ");
  Serial.println(analogRead(PotPin));
}  


//THE IF, ELSE IF, ELSE CONDITIONAL STATEMENTS
//Syntax:
//if (//condition) {
  //action;

//'if' is the first condition

//else if (//condition) {
  //action;

//else if (//condition) {
  //action;

 //'else if' is the next condition if the first condition

//else (
  //action;
