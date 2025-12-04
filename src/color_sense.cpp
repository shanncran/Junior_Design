#include <color.h>
#include <sensor.h>

// calibration script to determine the threshold values no matetr the surface

float rn;
float gn;
float bn;
int r;
int b;
int g;
float sum;

void color_loop() {
  digitalWrite(green_on, LOW);
  digitalWrite(red_on, LOW);
  digitalWrite(blue_on, LOW);
  // int ambient = read_avg(color_intensity_in);
  // Serial.print("Ambient: " + ambient);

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

  // normaliae
  // sum = r + g + b + 1e-6; // avoid /0
  // rn = (float)r / sum;
  // gn = (float)g / sum;
  // bn = (float)b / sum;

  // Serial.print("Raw: R=");
  // Serial.println(r);
  // Serial.print("Raw: B=");
  // Serial.println(b);
  // Serial.print("Raw: G=");
  // Serial.println(g);

  color_sense();
  // Serial.print("Raw: R=");
  // Serial.println(rn);
  // Serial.print("Raw: B=");
  // Serial.println(bn);
  // Serial.print("Raw: G=");
  // Serial.println(gn);
}

void color_sense(){
  if((r > 10)){
    Serial.print("yellow");
  }else if(b > 4){
    Serial.print("blue");
  }else if((r > 2) and (g < 4)){
    Serial.print("red");
  }else{
    Serial.print("black");
  }
}
