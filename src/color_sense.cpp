// #include <Arduino.h>
// // int intensity_in = A5;
// // int yellow_on = 2;
// // int red_on = 3;
// // int blue_on = 4;

// // int numSamples = 20;
// int read_avg();

// // int read_avg(){

// //   long sum = 0;
// //     for (int i = 0; i < numSamples; i++) {
// //       sum += analogRead(intensity_in);
// //       delay(2); // small delay between reads
// //     }
// //   return sum / numSamples;
// // }

// // void setup() {
// //   Serial.begin(9600);
// //   Serial.println("Serial Monitor Ready!");
// //   pinMode(yellow_on, OUTPUT);
// //   pinMode(red_on, OUTPUT);
// //   pinMode(blue_on, OUTPUT);
// //   // analogReference(INTERNAL);
// //   delay(2000);
// // }


// void colorLoop() {
  
//   digitalWrite(yellow_on, LOW);
//   digitalWrite(red_on, LOW);
//   digitalWrite(blue_on, LOW);
//   delay(2000);
//   int ambient = read_avg();

//   // yellow
//   digitalWrite(yellow_on, HIGH);
//   delay(2000);
//   int y = read_avg();
//   digitalWrite(yellow_on, LOW);

//   // yed
//   digitalWrite(red_on, HIGH);
//   delay(2000);
//   int r = read_avg();
//   digitalWrite(red_on, LOW);

//   // // blue
//   digitalWrite(blue_on, HIGH);
//   delay(2000);
//   int b = read_avg();
//   digitalWrite(blue_on, LOW);

//   // normaliae
//   float sum = r + y + b + 1e-6; // avoid /0
//   float rn = (float)r / sum;
//   float yn = (float)y / sum;
//   float bn = (float)b / sum;

//   Serial.print("Raw: R=");
//   Serial.println(rn*100);
//   Serial.print("Raw: B=");
//   Serial.println(bn*100);
//   Serial.print("Raw: Y=");
//   Serial.println(yn*100);

// }
