#include <distance.h>
#include <sensor.h>

// this is the most sensitive for white surfaces -> which the walls of the new box will be

// 16 bits for every int 
// a possible isse is that  analog read once is not enough to get a conclusive answer. instead i will average a few seconds fo reading


void dis_loop() {
  
  digitalWrite(infrared, LOW);
  delay(400);
  int ambient = read_avg(dist_intensity_in);
  digitalWrite(infrared, HIGH);
  delay(400);
  int infrared_read = read_avg(dist_intensity_in);
  Serial.println(infrared_read);

}
