#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set LCD address to 0x27 for 20 chars and 4 line display
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  Serial.begin(115200);

  Wire.begin(4,5);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(1, 0);
  lcd.print("Siya pa rin");
}

void loop() {
  // nothing
}
