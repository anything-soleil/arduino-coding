#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG 26
#define ECHO 25

// Set LCD address to 0x27 for 20 chars and 4 line display
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Wire.begin(4,5);

  lcd.init();
  lcd.backlight();
}

void loop() {
  // Send 10us pulse to trigger
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Read echo time
  long duration = pulseIn(ECHO, HIGH);

  // Convert to distance (cm)
  float distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  lcd.setCursor(1, 0);
  lcd.print(distance);
  lcd.setCursor(2, 1);
  lcd.print("cm");

  delay(500);
}