#include <motor.h>
#include <sensor.h>
#include <distance.h>
#include <color.h>

void setup() {
  motor_init();      // [`motor_init`](src/motor.cpp)
  // sensor_init();     // [`sensor_init`](src/sensor.cpp)
}

void loop(){
  // color_loop();
  printf("here\n");
  turnLeft(150);
  delay(300);  //
  stopMotors();
  while (1); //
  // printf("turn\n");
  // turn(100, 300);
  // delay(6000);
}


