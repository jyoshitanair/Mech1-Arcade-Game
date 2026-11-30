#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);

void lcdSetup() {
  Serial.print("Heyyyyy");

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Hello Arduino!");

  lcd.setCursor(0, 1);
  lcd.print("LCD is Working!");
}