#include <HCSR04.h>

// Ultrasonic Sensors

int FrontTRIG = 11;
int FrontECHO = 10;
int RightTRIG = 1;
int RightTECHO = 2;
int LeftTRIG = 12;
int LeftECHO = 13;
int BackTRIG = 7;
int BackECHO = 6; 
long duration1, cm1, inches1;
long duration2, cm2, inches2;
long duration3, cm3, inches3;
long duration4, cm4, inches4; 
/*HCSR04 hcfront(11, 10); //(trig, echo)
HCSR04 hcright(1, 2);
HCSR04 hcleft(12, 13);
HCSR04 hcback(7, 6); */

// Motors
int RMotor1 = 8;
int RMotor2 = 9;
int LMotor1 = 3;
int LMotor2 = 5;

//Motor speeds
const int NoSpeed=0;
const int TRNSPD = 50;
const int NormSPEED = 70;
const int FAST = 200;

void setup() {
  
  Serial.begin(9600);
}


void loop() {
  // hindi ko na alam kung makakaya pa ba 😭
  Serial.println(hc1.dist());
  Serial.println(hc2.dist()); 
  Serial.println(hc3.dist());
  delay(60);
  wallE ();
}

void wallE() {
  long duration1, distance1;
  digitalWrite(FrontTRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(FrontTRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(FrontTRIG, LOW);
  duration1 = pulseIn(FrontECHO, HIGH);
  distance1 = (duration1 / 2) / 29.1;

 Serial.print (" | Distance Front: ");
 Serial.println (distance1);
 Serial.println ("cm");

  long duration2, distance2;
  digitalWrite(RightTRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(RightTRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(RightTRIG, LOW);
  duration2 = pulseIn(RightTECHO, HIGH);
  distance2 = (duration2 / 2) / 29.1;

 Serial.print (" | Distance Right: ");
 Serial.println (distance2);
 Serial.println ("cm");

   long duration3, distance3;
  digitalWrite(LeftTRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(LeftTRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(LeftTRIG, LOW);
  duration3 = pulseIn(LeftECHO, HIGH);
  distance3 = (duration3 / 2) / 29.1;

 Serial.print (" | Distance Left: ");
 Serial.println (distance3);
 Serial.println ("cm");

    long duration4, distance4;
  digitalWrite(BackTRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(BackTRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(BackTRIG, LOW);
  duration4 = pulseIn(BackECHO, HIGH);
  distance4 = (duration4 / 2) / 29.1;

 Serial.print (" | Distance Back: ");
 Serial.println (distance4);
 Serial.println ("cm");

// MOVE FORWARD
 if (distance1 > 20 ){
 //front path is open 
        moveForward ();
  }

//TURN RIGHT 
 else if (distance2 > 20) {
 //right path is open
  stop ();
  delay (500);
  turnRight();
  delay (500);
 }

//TURN LEFT
 else if ((distance2 <= 20) && (distance3 > 20)){
 // right path is closed and left path is open
  if (distance1 <= 20){
  //front is closed
  stop ();  
  delay (1000);
  turnLeft();
  delay (500); 
  }
 }

//backing hahhaaha
else if ( distance1 <= 20 && distance2 <=20){
 // front and right paths are blocked
  if (distance3 <= 20){
    // left path is blocked
    stop();
    delay(500);
    moveBackward ();
    }
  }
}


void moveForward (){
  analogWrite(RMotor1, NormSPEED);
  analogWrite(RMotor2, NoSpeed);
  analogWrite(LMotor1, NormSpeed);
  analogWrite(LMotor2, NoSpeed);
  Serial.print(" | Moving forward ");
}

void moveBackward(){
  analogWrite(RMotor1, NoSpeed);
  analogWrite(RMotor2, NormSpeed);
  analogWrite(LMotor1, NoSpeed);
  analogWrite(LMotor2, NormSpeed);
   Serial.print(" | Moving backward");
}
}

void turnLeft (){
  analogWrite(RMotor1, TRNSPD);
  analogWrite(RMotor2, NoSpeed);
  analogWrite(LMotor1, NoSpeed);
  analogWrite(LMotor2, NoSpeed);
  analogWrite(LeftMotor, 0);
  Serial.print(" | Turning left");
  }

void turnRight(){
  analogWrite(RMotor1, NoSpeed);
  analogWrite(RMotor2, NoSpeed);
  analogWrite(LMotor1, TRNSPD);
  analogWrite(LMotor2, NoSpeed);
  Serial.print(" |turning right ");
}

void stop(){
  analogWrite(RMotor1, NoSpeed);
  analogWrite(RMotor2, NoSpeed);
  analogWrite(LMotor1, NoSpeed);
  analogWrite(LMotor2, NoSpeed);
  Serial.print(" | stopped ");
}
