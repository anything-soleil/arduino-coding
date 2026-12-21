#include <Buzzer.h>

Buzzer buzzer(11, 0);
const int button[] = {3, 4, 5};
int ButtonState[] = {0, 0, 0};
int lastButtonState[] = {0, 0, 0};
int password[] = {1, 2, 3, 3, 2, 1}; 
int level = 0;
int in3 = 9;
int in4 = 10;
int motorspeed = 90;

void setup() {
  pinMode(button[0], INPUT_PULLUP);
  pinMode(button[1], INPUT_PULLUP);
  pinMode(button[2], INPUT_PULLUP);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  level = 0;
}

void loop() {
  // Read the current state of each button
  for (int i = 0; i < 3; i++) {
    ButtonState[i] = digitalRead(button[i]);
  }

  // Check for changes in button state
  for (int i = 0; i < 3; i++) {
    if (ButtonState[i] != lastButtonState[i]) {
      // Check if the button is pressed
      if (ButtonState[i] == LOW) {
        // Verify the password
        if (i + 1 == password[level]) {
          level++;
        } else {
          level = 7; // Incorrect password indicator
        }
      }
      // Update the last button state
      lastButtonState[i] = ButtonState[i];
    }
  }

  // Check if the password was correctly entered
  if (level == 6) {
    MoveLock();
    CorrectBuzzer();
    level = 0;
  }

  // Check if the password was incorrectly entered
  if (level == 7) {
    IncorrectBuzzer();
    level = 0;
  }

  // Add a short delay to debounce the buttons
  delay(20);
}

void MoveLock() {
  analogWrite(in3, motorspeed);
  analogWrite(in4, 0);
  delay(210);
  analogWrite(in3, 0);
  analogWrite(in4, 0);
}

void CorrectBuzzer() {
  int time = 400; // Length of each note in milliseconds

  // Wherever you go
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_G4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_D4, time * 4);
  
  // Whatever you do
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_D4, time);
  buzzer.sound(NOTE_E4, time);
  buzzer.sound(NOTE_F4, time);
  buzzer.sound(NOTE_E4, time * 3);

  // I will be right here waiting for you
  buzzer.sound(NOTE_C4, time);
  buzzer.sound(NOTE_C4, time * 2);
  buzzer.sound(NOTE_D4, time * 2);
  buzzer.sound(NOTE_E4, time * 2);
  buzzer.sound(NOTE_D4, time * 2);
  buzzer.sound(NOTE_C4, time * 2);
  buzzer.sound(NOTE_B3, time);
  buzzer.sound(NOTE_A3, time);
  buzzer.sound(NOTE_G3, time * 2);
}

void IncorrectBuzzer() {
  int time = 200; // Length of each note in milliseconds

  // Super Mario death sound melody
  buzzer.sound(NOTE_B4, time);
  buzzer.sound(NOTE_F5, time * 2);
  buzzer.sound(NOTE_F5, time);
  buzzer.sound(NOTE_F5, time);
  buzzer.sound(NOTE_E5, time);
  buzzer.sound(NOTE_D5, time);
  buzzer.sound(NOTE_C5, time * 2);
}
