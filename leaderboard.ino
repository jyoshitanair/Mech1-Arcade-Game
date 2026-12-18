#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include "leaderboard_melody.h"

LiquidCrystal_I2C lcd(0x3F, 16, 2);

char lcd_row_1[17], lcd_row_2[17];

const int buzzerPin = 4;

const size_t songLength = sizeof(melody) / sizeof(melody[0]);
const uint16_t noteGapMs = 12;

size_t musicNoteIndex = 0;
unsigned long musicNoteStart = 0;
uint16_t currentNoteDuration = 0;

void setup() {
  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcdLoop();

  playNextNote();
}

void loop() {
  receiveScores();
  updateMusic();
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

  EEPROM.update(address, score & 0xFF);
  EEPROM.update(address + 1, (score >> 8) & 0xFF);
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

void receiveScores() {
  if (Serial.available()) {
    int score = Serial.parseInt();

    if (score > 0) {
      addScore(score);
      lcdLoop();
    }
  }
}

void playNextNote() {
  const MelodyNote &note = melody[musicNoteIndex];
  const uint16_t frequency = pgm_read_word(&note.frequencyHz);
  currentNoteDuration = pgm_read_word(&note.durationMs);

  if (frequency > 0) {
    tone(buzzerPin, frequency, currentNoteDuration - noteGapMs);
  } else {
    noTone(buzzerPin);
  }

  musicNoteStart = millis();
}

void updateMusic() {
  if (millis() - musicNoteStart >= currentNoteDuration) {
    musicNoteIndex++;

    if (musicNoteIndex >= songLength) {
      musicNoteIndex = 0;
    }

    playNextNote();
  }
}
