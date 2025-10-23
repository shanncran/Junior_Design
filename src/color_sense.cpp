#include <color.h>
#include <sensor.h>

void color_loop() {
  digitalWrite(yellow_on, LOW);
  digitalWrite(red_on, LOW);
  digitalWrite(blue_on, LOW);
  delay(2000);
  int ambient = read_avg(color_intensity_in);

  // yellow
  digitalWrite(yellow_on, HIGH);
  delay(2000);
  int y = read_avg(color_intensity_in);
  digitalWrite(yellow_on, LOW);

  // yed
  digitalWrite(red_on, HIGH);
  delay(2000);
  int r = read_avg(color_intensity_in);
  digitalWrite(red_on, LOW);

  // // blue
  digitalWrite(blue_on, HIGH);
  delay(2000);
  int b = read_avg(color_intensity_in);
  digitalWrite(blue_on, LOW);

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
