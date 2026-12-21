#include <Buzzer.h>

Buzzer buzzer(11, 0); // Initialize the buzzer on pin 11

void setup() {}

void loop() {
  /*int time = 400; // Length of each note in milliseconds

  /Wherever you go
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_D4, time * 4);
  
  //Whatever you do
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time * 3);

  //I will be right here waiting for you
  buzzer.sound(NOTE_C4, time);
  buzzer.sound(NOTE_C4, time * 2);
  buzzer.sound(NOTE_D4, time * 2);
  buzzer.sound(NOTE_E4, time * 2);
  buzzer.sound(NOTE_D4, time * 2);
  buzzer.sound(NOTE_C4, time * 2);
  buzzer.sound(NOTE_B3, time);
  buzzer.sound(NOTE_A3, time);
  buzzer.sound(NOTE_G3, time * 2);
  */
  int time = 200; // Length of each note in milliseconds

  // Super Mario death sound melody
  buzzer.sound(NOTE_B4, time);
  buzzer.sound(NOTE_F5, time * 2);
  buzzer.sound(NOTE_F5, time);
  buzzer.sound(NOTE_F5, time);
  buzzer.sound(NOTE_E5, time);
  buzzer.sound(NOTE_D5, time);
  buzzer.sound(NOTE_C5, time * 2);

  buzzer.end(2000); // Wait 2 seconds before stopping
}