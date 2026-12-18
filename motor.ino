const int enable = 12; 
const int left = 10; 
const int right = 9; 
void setup() {
  pinMode(enable, OUTPUT);
  pinMode(left, OUTPUT);
  pinMode(right, OUTPUT);
}

void loop() {
    digitalWrite(enable, HIGH);
    digitalWrite(left, HIGH);
    digitalWrite(right, LOW);
}
