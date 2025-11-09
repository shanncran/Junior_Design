#include <Arduino.h>
#include <sensor.h>

// averaging function for multiple analog reads
int read_avg(int intensity_in){
  long sum = 0;
    for (int i = 0; i < numSamples; i++) {
      sum += analogRead(intensity_in);
      delay(2); // small delay between reads
    }
  return sum / numSamples;
}

//initalize both the distance and color sensors
int sensor_init(){
  Serial.begin(9600); // debugging for reading right now
  Serial.println("Serial Monitor Ready!");

  pinMode(infrared, OUTPUT); // turn on inraredled

  // tuen on all the colors
  pinMode(yellow_on, OUTPUT);
  pinMode(red_on, OUTPUT);
  pinMode(blue_on, OUTPUT);
  delay(2000);
  // file = file.open("sensor_data.csv", "w");
}
