const int pins[3] = {10,11,12};
const int buzzerPin = 2;
//states
int last[3] = {false,false,false};
int current[3] = {false,false,false};
//other 
int output = 1; 
int curPoints = 0; 
int lastCurPoints = 0; 

void setup() {
  //INPUT
  for(int i =0 ; i<=3;i++){
    pinMode(pins[i], INPUT);
  }
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  for(int i = 0; i <3; i++) {
    current[i] = digitalRead(pins[i]);
    if(last[i] != current[i] && current[i] == HIGH){
      //one of them has had a point added
      curPoints++;
      Serial.println(curPoints); 
    }
    last[i] = current[i];
  }
  if (lastCurPoints != curPoints){ 
    playBuzzer(); 
  }
  Serial.println(curPoints);
}
void playBuzzer(){ 
  tone(buzzerPin, 1000);
  delay(1000);
  noTone(buzzerPin);
  lastCurPoints = curPoints;
}
