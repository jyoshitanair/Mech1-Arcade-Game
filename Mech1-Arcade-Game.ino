#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int pins[4] = { 10, 11, 12, 13 };
const int buzzerPin = 2;

//states
int last[4] = { HIGH, HIGH, HIGH, HIGH };
int current[4] = { HIGH, HIGH, HIGH, HIGH };
unsigned long lastDetection[4] = { 0, 0, 0, 0 };
const unsigned long detectionDelay = 500;

//other
unsigned long buzzerStart = 0;
unsigned long gameStart = 0;
unsigned long lastLCDUpdate = 0;

const unsigned long gameDuration = 180000;

int curPoints = 0;
int lastCurPoints = 0;

bool buzzerActive = false;
bool gameFinished = false;

void setup() {
  for (int i = 0; i <= 3; i++) {
    pinMode(pins[i], INPUT);
  }

  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  gameStart = millis();
}

void loop() {
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - gameStart;

  if (elapsed >= gameDuration) {
    if (!gameFinished) {
      noTone(buzzerPin);
      buzzerActive = false;
      gameFinished = true;

      Serial.print("Final Score: ");
      Serial.println(curPoints);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Final Score: ");
      lcd.print(curPoints);

      lcd.setCursor(0, 1);
      lcd.print("TIME'S UP!");
    }

    return;
  }

  for (int i = 0; i <= 3; i++) {
  current[i] = digitalRead(pins[i]);

  if (last[i] == HIGH && current[i] == LOW) {
    if (currentTime - lastDetection[i] >= detectionDelay) {
      curPoints++;
      lastDetection[i] = currentTime;
      playBuzzer();
    }
  }

  last[i] = current[i];
}

  if (buzzerActive && currentTime - buzzerStart >= 1000) {
    noTone(buzzerPin);
    buzzerActive = false;
  }

  if (currentTime - lastLCDUpdate >= 200) {
    lastLCDUpdate = currentTime;

    int remainingSeconds = (gameDuration - elapsed + 999) / 1000;
    int minutes = remainingSeconds / 60;
    int seconds = remainingSeconds % 60;

    lcd.setCursor(0, 0);
    lcd.print("Score: ");
    lcd.print(curPoints);
    lcd.print("         ");

    lcd.setCursor(0, 1);
    lcd.print("Time: ");

    if (minutes < 10) lcd.print("0");
    lcd.print(minutes);
    lcd.print(":");

    if (seconds < 10) lcd.print("0");
    lcd.print(seconds);

    lcd.print("        ");
  }
}

void playBuzzer() {
  tone(buzzerPin, 1000);
  buzzerActive = true;
  buzzerStart = millis();
}
