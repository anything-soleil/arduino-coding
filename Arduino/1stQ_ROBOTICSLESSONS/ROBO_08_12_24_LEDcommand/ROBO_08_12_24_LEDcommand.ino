int LED = 13;
int DEL = 2000;

void setup() {
  pinMode(LED, OUTPUT);
  
  Serial.begin(9600);   
}

void loop() {
  if (Serial.available()) {
    String ch;
    ch = Serial.readString(); 
    ch.trim();
    if (ch == "on" || ch == "ON") {
      digitalWrite(LED, HIGH);
      Serial.println("LED IS ON");
    }
    else if (ch == "off" || ch == "OFF") {
      digitalWrite(LED, LOW);
      Serial.println("LED IS OFF");
    }
    else {
      Serial.println("WRONG COMMAND...");
      delay(1000);
    }
  }
  Serial.println("WAITING COMMAND...");
  delay(1000);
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
