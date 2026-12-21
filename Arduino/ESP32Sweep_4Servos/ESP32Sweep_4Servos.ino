#include <ESP32Servo.h>

Servo myservo1;  // create servo object to control a servo
Servo myservo2;
Servo myservo3;
Servo myservo4;

int pos1 = 0;    // variable to store the servo position
int pos2 = 0;
int pos3 = 0;
int pos4 = 0;
// Recommended PWM GPIO pins on the ESP32 include 2,4,12-19,21-23,25-27,32-33 
// Possible PWM GPIO pins on the ESP32-S2: 0(used by on-board button),1-17,18(used by on-board LED),19-21,26,33-42
// Possible PWM GPIO pins on the ESP32-S3: 0(used by on-board button),1-21,35-45,47,48(used by on-board LED)
// Possible PWM GPIO pins on the ESP32-C3: 0(used by on-board button),1-7,8(used by on-board LED),9-10,18-21
int servoPin1 = 13;
int servoPin2 = 12;
int servoPin3 = 14;
int servoPin4 = 27;


void setup() {
	ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
	myservo1.setPeriodHertz(50);
	myservo2.setPeriodHertz(50);
	myservo3.setPeriodHertz(50);
	myservo4.setPeriodHertz(50);
	myservo1.attach(servoPin1, 1000, 2000);
	myservo2.attach(servoPin2, 1000, 2000);
	myservo3.attach(servoPin3, 1000, 2000);
	myservo4.attach(servoPin4, 1000, 2000); // attaches the servo on pin 18 to the servo object
	// using default min/max of 1000us and 2000us
	// different servos may require different min/max settings
	// for an accurate 0 to 180 sweep
}

void loop() {
	for (pos1 = 0; pos1 <= 180; pos1 += 1) { 
		myservo1.write(pos1);
		delay(15);
	}
	for (pos1 = 180; pos1 >= 0; pos1 -= 1) { 
		myservo1.write(pos1);    
		delay(15);             
	}
	for (pos2 = 0; pos2 <= 180; pos2 += 1) { 
		myservo2.write(pos2);
		delay(15);
	}
	for (pos2 = 180; pos2 >= 0; pos2 -= 1) { 
		myservo2.write(pos2);    
		delay(15);             
	}
	for (pos3 = 0; pos3 <= 180; pos3 += 1) { 
		myservo3.write(pos3);
		delay(15);
	}
	for (pos3 = 180; pos3 >= 0; pos3 -= 1) { 
		myservo3.write(pos3);    
		delay(15);             
	}
	for (pos4 = 0; pos4 <= 180; pos4 += 1) { 
		myservo4.write(pos4);
		delay(15);
	}
	for (pos4 = 180; pos4 >= 0; pos4 -= 1) { 
		myservo4.write(pos4);    
		delay(15);             
	}
}