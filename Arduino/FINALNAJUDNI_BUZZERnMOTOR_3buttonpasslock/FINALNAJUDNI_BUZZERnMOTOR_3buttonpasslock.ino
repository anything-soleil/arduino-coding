#include <Buzzer.h>

Buzzer buzzer(11, 0);
const int button[]={3,4,5};
int ButtonState[]={0,0,0,0,0};
int lastButtonState[]={0,0,0,0,0};
int password[]={1,2,3,3,1,2}; 
int level=0;
int in3=9;
int in4=10;
int motorspeed=30;
int errorCounter=0;

void setup() {
  pinMode(button[0], INPUT_PULLUP);
  pinMode(button[1], INPUT_PULLUP);
  pinMode(button[2], INPUT_PULLUP);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  level = 0;

  // Initialize lastButtonState to match initial ButtonState
  for (int i = 0; i < 3; ++i) {
    lastButtonState[i] = digitalRead(button[i]);
  }
}

void loop() {
  for (int i = 0; i<3; i++) {
    ButtonState[i]=digitalRead(button[i]);
  }
  
  for (int i=0; i<3; i++) {
    if (ButtonState[i] != lastButtonState[i]) {
      if (ButtonState[i]==1) {
        switch (level) {
          case 0:
            if (i+1==password[0]) level++;
            else level=7;
            break;
          case 1:
            if (i+1==password[1]) level++;
            else level=7;
            break;
          case 2:
            if (i+1==password[2]) level++;
            else level=7;
            break;
          case 3:
            if (i+1==password[3]) level++;
            else level=7;
            break;
          case 4:
            if (i+1==password[4]) level++;
            else level=7;
            break;
          case 5:
            if (i+1==password[5]) level++;
            else level=7;
            break;
        }
      }
      lastButtonState[i]=ButtonState[i];
    }
  }

  if (level==6) {
    MoveLock();
    CorrectBuzzer();
    level=0;
    errorCounter=0;
  }

  if (level==7) {
    for (int j=0; j<1; j++) {
      IncorrectBuzzer();
      errorCounter++;
    }
    level=0;
  }
  
  if (errorCounter==3) {
    AlarmBuzzer();
  }
  delay(20);
}

void MoveLock() {
  analogWrite(in3, motorspeed);
  analogWrite(in4, 0);
  delay(1000);
  analogWrite(in3, 0);
  analogWrite(in4, 0);
}

void AlarmBuzzer() {
  int time = 200; // Length of each note in milliseconds
  int halfTime = time / 2; // Half the time for smoother modulation

  // Police siren tone pattern with smooth frequency modulation
  for (int i = 0; i < 4; ++i) {
    buzzer.sound(NOTE_C5, halfTime);
    delay(halfTime);
    buzzer.sound(NOTE_G5, halfTime);
    delay(halfTime);
  }
}

void CorrectBuzzer() {
  int time = 400; // Length of each note in milliseconds

  //Wherever you go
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
