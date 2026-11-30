// const int enable = 12; 
// const int left = 10; 
// const int right = 9; 
// const int button = 8; 
// bool ooo = false;
// int lastbutton = HIGH;
// void setup() {
//   pinMode(button, INPUT_PULLUP);
//   pinMode(enable, OUTPUT);
//   pinMode(left, OUTPUT);
//   pinMode(right, OUTPUT);
//   Serial.begin(9600);
// }

// void loop() {
//   int current_button = digitalRead(button);
//   if(current_button ==LOW && lastbutton == HIGH){
//     ooo = !ooo;
//     Serial.println("buttonclicked");
//     delay(50);
//   }
//   if(ooo){
//     Serial.println("MOTORON");
//     digitalWrite(enable, HIGH);
//     digitalWrite(left, HIGH);
//     digitalWrite(right, LOW);
//   }else{
//     digitalWrite(enable, LOW);
//     digitalWrite(left, LOW);
//     digitalWrite(right, LOW);
//   }
//   lastbutton = current_button;
// }
