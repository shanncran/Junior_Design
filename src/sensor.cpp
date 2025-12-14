#include <Arduino.h>
#include <sensor.h>

// calibration script to determine the threshold values no matetr the surface
int r, g, b;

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
  pinMode(green_on, OUTPUT);
  pinMode(red_on, OUTPUT);
  pinMode(blue_on, OUTPUT);
}

Color color_loop() {
  digitalWrite(green_on, LOW);
  digitalWrite(red_on, LOW);
  digitalWrite(blue_on, LOW);

  // green
  digitalWrite(green_on, HIGH);
  g = read_avg(color_intensity_in);
  digitalWrite(green_on, LOW);

  // red
  digitalWrite(red_on, HIGH);
  r = read_avg(color_intensity_in);
  digitalWrite(red_on, LOW);

  // // blue
  digitalWrite(blue_on, HIGH);
  b = read_avg(color_intensity_in);
  digitalWrite(blue_on, LOW);

  return color_sense(r, g, b);
}

Color color_sense(int r, int g, int b) {
    if (r > 10) {
        // Serial.println("yellow");
        return YELLOW;
    } else if (b > 4) {
        // Serial.println("blue");
        return BLUE;
    } else if (r > 2 && g < 4) {
        // Serial.println("red");
        return RED;
    } else {
        // Serial.println("black");
        return BLACK;
    }
}

void dis_loop() {
  
  digitalWrite(infrared, LOW);
  delay(400);
  int ambient = read_avg(dist_intensity_in);
  digitalWrite(infrared, HIGH);
  delay(400);
  int infrared_read = read_avg(dist_intensity_in);
  Serial.println(infrared_read);

}