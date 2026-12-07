const int pins[3] = { 10, 11, 12 };
const int buzzerPin = 2;
//states
int last[3] = { HIGH, HIGH, HIGH };
int current[3] = { HIGH, HIGH, HIGH };
//other
unsigned long buzzerStart = 0;
int curPoints = 0;
int lastCurPoints = 0;
bool buzzerActive = false;
void setup() {
  //INPUT
  for (int i = 0; i <= 2; i++) {
    pinMode(pins[i], INPUT);
  }
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i <= 2; i++) {
    current[i] = digitalRead(pins[i]);
    if (last[i] == HIGH && current[i] == LOW) {
      //one of them has had a point added
      curPoints++;
      Serial.println(curPoints);
      playBuzzer();
    }
    last[i] = current[i];
  }
  if (buzzerActive && millis() - buzzerStart >= 1000) {
    noTone(buzzerPin);
  }
}
void playBuzzer() {
  tone(buzzerPin, 1000);
  buzzerActive = true;
  buzzerStart = millis();
}
