//MOTOR DRIVER: L298
/*Make sure that Motor A's positive terminal should be connected to the Output 1 of L298N while
  negative terminal is connected to Output 2 of L298N. Motor B's positive terminal should be
  connected to the Output 3 of L298N while negative terminal is connected to Output 4 of L298N.
  SOME PARTS OF THIS CODE ARE NOT YET IMPLEMENTED
*/
//millis for attack
const unsigned long eventTime1_Attack = 10;
unsigned long previousTime1 = 0;

//millis for moving forward
const unsigned long eventTime2_forward = 13;
unsigned long previousTime2 = 0;

//millis for front border sensor
const unsigned long eventTime3_FSensorDetect = 11;
unsigned long previousTime3 = 0;

//millis for oblique right movement
const unsigned long eventTime4_OblqRight = 1001;
unsigned long previousTime4 = 0;

//millis for oblique left movement
const unsigned long eventTime5_OblqLeft = 2001;
unsigned long previousTime5 = 0;

//millis for ChangeStrat
const unsigned long eventTime6_ChangeStrat = 7001;
unsigned long previousTime6 = 0;

//Motor A
const int motorAPin1IN  = 3; //input pin 1 of the motor driver
const int motorAPin2IN  = 5; //input pin 2 of the motor driver
//Motor B
const int motorBPin3IN  = 6; //input pin 3 of the motor driver
const int motorBPin4IN  = 9; //input pin 4 of the motor driver

//MOTOR SPEED
const int SPEED = 175; //Set the value between 1-255 to adjust the speed of your robot
const int ATKSPD = 200;
const int ATKSPD2 = 255;
const int TURNSPD = 255;
const int OBLQ1 = 255;
const int OBLQ2 = 100;

//ULTRASONIC PIN
int trigPin1 = 12;    // Trigger
int echoPin1 = 13;    // Echo
long duration1, cm1, inches1;
int trigPin2 = 11;    // Trigger
int echoPin2 = 10;    // Echo
long duration2, cm2, inches2;
int trigPin3 = 1;    // Trigger
int echoPin3 = 2;    // Echo
long duration3, cm3, inches3;//

//ULTRASONIC DISTANCE
const int frontDistance = 40; //Change the value if you want to adjust the distance. 35cm is the default distance
const int rightDistance = 40; //Change the value if you want to adjust the distance. 35cm is the default distance
const int leftDistance = 40; //Change the value if you want to adjust the distance. 35cm is the default distance

//BORDER SENSORS PINS (Add more if you will use more than 2 sensors)
const int FLeft = 7;
const int FRight = 8;

//BORDER COLOR (Change if the border color value is interchanged. Always check serial monitor.)
const int White = 0;
const int Black = 1;

//DELAYS
const int TurnDelay = 250;
const int BackDelay = 150;
const int Atk2Delay = 1000;

//FOR STRATEGY LATER. For advanced sumobot programming
int strategy;

void attack () { //void function for forward spin of motor A and motor B, Attack
  analogWrite(motorAPin1IN, ATKSPD);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, ATKSPD);
  Serial.println(" | attacking");
}

void attack2 () { //void function for forward spin of motor A and motor B, Attack
  analogWrite(motorAPin1IN, ATKSPD2);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, ATKSPD2);
  Serial.println(" | attacking");
}

void backward () { //void function for backward spin of motor A and motor B
  analogWrite(motorAPin1IN, 0);
  analogWrite(motorAPin2IN, TURNSPD);
  analogWrite(motorBPin3IN, TURNSPD);
  analogWrite(motorBPin4IN, 0);
  Serial.println(" | moving back");
}

void forward() { //void function for forward spin of motor A and motor B
  analogWrite(motorAPin1IN, SPEED);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, SPEED);
  Serial.println(" | forwarding");
}

void turnright() { //void function for backward spin of motor A and forward spin of motor B
  analogWrite(motorAPin1IN, TURNSPD);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, TURNSPD);
  analogWrite(motorBPin4IN, 0);
  Serial.println(" | turning right");
}

void turnleft() { //void function for forward spin of motor A and backward spin of motor B
  analogWrite(motorAPin1IN, 0);
  analogWrite(motorAPin2IN, TURNSPD);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, TURNSPD);
  Serial.println(" | turning left");
}
/*FOR ADVANCED PROGRAMMING
void obliqueright() { //void function for backward spin of motor A and forward spin of motor B
  analogWrite(motorAPin1IN, OBLQ1);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, OBLQ2);
  Serial.println(" | oblique right");
}

void obliqueleft() { //void function for forward spin of motor A and backward spin of motor B
  analogWrite(motorAPin1IN, OBLQ2);
  analogWrite(motorAPin2IN, 0);
  analogWrite(motorBPin3IN, 0);
  analogWrite(motorBPin4IN, OBLQ1);
  Serial.println(" | oblique left");
}
*/

void setup() {
  Serial.begin(9600);
  //MOTOR A
  pinMode(motorAPin1IN, OUTPUT);
  pinMode(motorAPin2IN, OUTPUT);

  //MOTOR B
  pinMode(motorBPin3IN, OUTPUT);
  pinMode(motorBPin4IN, OUTPUT);

  //BORDER SENSORS
  pinMode(FLeft, INPUT);//FRONT LEFT
  pinMode(FRight, INPUT);//FRONT RIGHT

  //ULTRASONIC SENSOR
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(trigPin3, OUTPUT);
  pinMode(echoPin3, INPUT);

  //LED INDICATOR
  pinMode(13, OUTPUT);

  //START DELAY
  for (int i = 0; i < 2; i++) {
    digitalWrite(13, HIGH);
    delay(TurnDelay);
    digitalWrite(13, LOW);
    delay(1000);
  }
}

void loop() {
  Serial.print("FSensor Left: ");
  Serial.print(digitalRead (FLeft));
  Serial.print(" | FSensor Right: ");
  Serial.print(digitalRead (FRight));

  sumo(); //void function for the sumobot
}

void sumo () {
  long duration1, distance1;
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);
  duration1 = pulseIn(echoPin1, HIGH);
  distance1 = (duration1 / 2) / 29.1;

  Serial.print(" | Distance Front: ");
  Serial.print(distance1);
  Serial.print("cm");

     
  long duration2, distance2;
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  duration2 = pulseIn(echoPin2, HIGH);
  distance2 = (duration2 / 2) / 29.1;

  Serial.print(" | Distance Left: ");
  Serial.print(distance2);
  Serial.print("cm");

  long duration3, distance3;
  digitalWrite(trigPin3, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin3, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin3, LOW);
  duration3 = pulseIn(echoPin3, HIGH);
  distance3 = (duration3 / 2) / 29.1;

  Serial.print(" | Distance Right: ");
  Serial.print(distance3);
  Serial.print("cm");

  unsigned long currentTime = millis();
  
  //MOVE FORWARD
  if (currentTime - previousTime2 >= eventTime2_forward) {
    forward();
    previousTime2 = currentTime;
  }

  if (currentTime - previousTime3 >= eventTime3_FSensorDetect) {
    //BORDER LEFT
    if (digitalRead(FLeft) == White) {
      backward();
      delay(BackDelay);
      turnright();
      delay(TurnDelay);
    }
    //BORDER RIGHT
    else if (digitalRead(FRight) == White) {
      backward();
      delay(BackDelay);
      turnleft();
      delay(TurnDelay);
      previousTime3 = currentTime;
    }
  }

  if (currentTime - previousTime1 >= eventTime1_Attack) {
    //Ultrasonic FRONT
    if (distance1 < frontDistance )//change the value if you want it to detect opponents further or nearer.
    { attack2();
      delay(250);

      //BORDER
      if (digitalRead(FLeft) == White || digitalRead(FRight) == White) {
        backward();
        delay(TurnDelay);
      }
    }
/*    else if (distance2 < leftDistance )//change the value if you want it to detect opponents further or nearer.
    { turnleft();
      delay(250);
    }

    else if (distance3 < rightDistance )//change the value if you want it to detect opponents further or nearer.
    { turnright();
      delay(250);
    }
*/
    previousTime1 = currentTime;
  }

/*
//change strat
  if (currentTime - previousTime6 >= eventTime6_ChangeStrat) {
  obliqueright();
  delay(1000);
  obliqueleft();
  delay(1000);
  previousTime6 = currentTime;
}*/
}
