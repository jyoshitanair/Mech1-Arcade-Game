#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);

char lcd_row_1[17], lcd_row_2[17];

void lcdSetup() {
  Serial.print("Heyyyyy");

  lcd.init();
  lcd.backlight();
}

void lcdLoop() {
  sprintf(lcd_row_1, "1. %-5d3. %-5d", getScore(0), getScore(2));
  sprintf(lcd_row_2, "2. %-5d4. %-5d", getScore(1), getScore(3));

  lcd.setCursor(0, 0);
  lcd.print(lcd_row_1);

  lcd.setCursor(0, 1);
  lcd.print(lcd_row_2);
}

int getScore(int index) {
  int address = index * 2;

  return EEPROM[address] | (EEPROM[address + 1] << 8);
}

void setScore(int index, int score) {
  int address = index * 2;

  EEPROM[address] = score & 0xFF;
  EEPROM[address] = (score >> 8) & 0xFF;
}

void addScore(int score) {
  for (int i = 0; i < 4; i++) {
    if (score > getScore(i)) {

      for (int j = 3; j > i; j--) {
        setScore(j, getScore(j - 1));
      }

      setScore(i, score);
      return;
    }
  }
}