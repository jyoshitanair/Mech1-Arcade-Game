// #include <Servo.h>
// Servo myservo1; 
// int servo1Deg = 180; 
// Servo myservo2;
// int servo2Deg = 180;  
// Servo myservo3; 
// int servo3Deg = 180; 
// Servo myservo4; 
// int servo4Deg = 180; 
// Servo myservo5; 
// int servo5Deg = 180; 
// int randomNumberOfServos = 0; 
// unsigned long previousMillis = 0; 
// unsigned long currentMillis = 0 ; 
// unsigned long randomFloat = (random(0, 2147483647) / 2147483647.0)*3000;
// void setup() {
//   myservo1.attach(2);
//   myservo2.attach(3);
//   myservo3.attach(4);
//   myservo4.attach(5);
//   myservo5.attach(6);
  
//   myservo1.write(servo1Deg);
//   myservo2.write(servo2Deg);
//   myservo3.write(servo3Deg);
//   myservo4.write(servo4Deg);
//   myservo5.write(servo5Deg);
// }

// void loop() {
//   currentMillis = millis();
//   if (currentMillis - previousMillis >= randomFloat) {
//     randomFloat = (random(0, 2147483647) / 2147483647.0)*3000;
//     previousMillis = currentMillis;
//     if(randomNumberOfServos <= 0){
//       randomNumberOfServos = random(1,6);
//     }
//     int randomServo = random(1,6);
//     callServo(randomServo);
//     randomNumberOfServos --;
//   }
// }
// void callServo(int randomServo){
//     int newServo = 180;
//     switch(randomServo){
//       case 1: 
//         newServo = (servo1Deg == 180)? 90: 180; 
//         myservo1.write(newServo);
//         servo1Deg = newServo;
//         break;
//       case 2: 
//         newServo = (servo2Deg == 180)? 90: 180; 
//         myservo2.write(newServo);
//         servo2Deg = newServo;
//         break;
//       case 3: 
//         newServo = (servo3Deg == 180)? 90: 180; 
//         myservo3.write(newServo);
//         servo3Deg = newServo;
//         break;
//       case 4: 
//         newServo = (servo4Deg == 180)? 90: 180; 
//         myservo4.write(newServo);
//         servo4Deg = newServo;
//         break;
//       case 5: 
//         newServo = (servo5Deg == 180)? 90: 180; 
//         myservo5.write(newServo);
//         servo5Deg = newServo;
//         break;
//     }
// }
