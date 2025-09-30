#include <Arduino.h>
int intensity_in = A5;
int infrared = 2;
int numSamples = 20;

// this is the most sensitive for white surfaces -> which the walls of the new box will be

// 16 bits for every int 
// a possible isse is that analog read once is not enough to get a conclusive answer. instead i will average a few seconds fo reading
int read_avg(){

  long sum = 0;
    for (int i = 0; i < numSamples; i++) {
      sum += analogRead(intensity_in);
      delay(2); // small delay between reads
    }
  return sum / numSamples;
}

void setup() {
  Serial.begin(9600);
  Serial.println("Serial Monitor Ready!");
  pinMode(infrared, OUTPUT);
  // analogReference(INTERNAL);
  delay(2000);
}

void loop() {
  
  digitalWrite(infrared, LOW);
  delay(400);
  int ambient = read_avg();

  digitalWrite(infrared, HIGH);
  delay(400);
  int infrared_read = read_avg();
  Serial.println(infrared_read);


}
