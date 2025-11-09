#include <motor.h>
#include <sensor.h>
#include <distance.h>
#include <color.h>

void setup() {
  // motor_init();      // [`motor_init`](src/motor.cpp)
  sensor_init();     // [`sensor_init`](src/sensor.cpp)
}

void loop(){
  color_loop();
  // printf("here\n");
  // drive(250);
  // delay(3000);
  // printf("turn\n");
  // turn(100, 300);
  // delay(6000);
}


