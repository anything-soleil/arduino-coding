//VARIABLES
const byte sml = 12; //Small boxes that can stor small values
//const makes the variable fixed
int large = 1234; //large boxes that can store larte values
long laaaaaarrrge = 1234567890; //very large boxes that can store very large values
float decimal = 10.3; //boxes that can store decimals ex. 10.9 
String text = "Hello World"; //boxes that can store text ex. "Hello World"

const int LED = 13;
int DEL = 2000;

void setup() {
  pinMode(LED, OUTPUT);
  
  Serial.begin(9600); //this calls on the Serial Monitor Function 
  
}

void loop() {
  digitalWrite(LED, HIGH); //Makes the LED turn ON.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn ON for 1s.  

  digitalWrite(LED, LOW); //Make the LED OFF.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn OFF for 1s.
  
  digitalWrite(LED, HIGH); //Makes the LED turn ON.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn ON for 1s.  

  digitalWrite(LED, LOW); //Make the LED OFF.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn OFF for 1s.
  
  digitalWrite(LED, HIGH); //Makes the LED turn ON.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn ON for 1s.  

  digitalWrite(LED, LOW); //Make the LED OFF.
  Serial.print("LED Value: ");
  Serial.println(digitalRead(LED));
  delay(DEL); //allow the LED to turn OFF for 1s.
  
  DEL -= 100; //decremental

  //CTRL + F 
  
}
