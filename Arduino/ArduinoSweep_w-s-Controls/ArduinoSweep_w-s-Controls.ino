/* Sweep
 by BARRAGAN <http://barraganstudio.com>
 This example code is in the public domain.

 modified 8 Nov 2013
 by Scott Fitzgerald
 https://www.arduino.cc/en/Tutorial/LibraryExamples/Sweep
*/

#include <Servo.h>

Servo myservo;  // create Servo object to control a servo
// twelve Servo objects can be created on most boards

int pos = 0;    // variable to store the servo position

void setup() {
  Serial.begin(9600);
  myservo.attach(9);  // attaches the servo on pin 9 to the Servo object
}

void loop() {
  if (Serial.available() > 0) { // Check if data is available from serial port
    char fmod = Serial.read();

    if (fmod == 'w') {
      pos = pos + 30;
      if (pos > 180) pos = 180;
      myservo.write(pos);
      Serial.print("Servo position: ");
      Serial.println(pos);
      delay(15);
    } if (fmod == 's') {
      pos = pos - 30;
      if (pos < 0) pos = 0;
      myservo.write(pos);
      Serial.print("Servo position: ");
      Serial.println(pos);
      delay(15);
    } else if (fmod == 'r') {
      pos = 0;
      myservo.write(pos);
      Serial.print("Servo position: ");
      Serial.println(pos);
      delay(15);
    }
  }
}

  // for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
  //   in steps of 1 degree
  //   yservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15 ms for the servo to reach the position
  // }
  // for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15 ms for the servo to reach the position
  // }