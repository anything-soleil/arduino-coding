#include <Buzzer.h>

Buzzer buzzer(11, 0); // Initialize the buzzer on pin 11

void setup() {}

void loop() {
  int time = 500; // Length of each note in milliseconds

  // First line of Twinkle, Twinkle, Little Star
  buzzer.sound(NOTE_C4, time);
  buzzer.sound(NOTE_C4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_A4, time);
  buzzer.sound(NOTE_A4, time);
  buzzer.sound(NOTE_G4, time * 2);

  // Second line of Twinkle, Twinkle, Little Star
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_C4, time * 2);

  // Third line of Twinkle, Twinkle, Little Star
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_D4, time * 2);

  // Fourth line of Twinkle, Twinkle, Little Star
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_D4, time * 2);

  // End the melody
  buzzer.end(2000); // Wait 2 seconds before stopping
}