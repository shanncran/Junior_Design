#include <lane_following.h>

void setup() {
  motor_init();      // [`motor_init`](src/motor.cpp)
  sensor_init();     // [`sensor_init`](src/sensor.cpp)
}

void loop(){
  lane_following();
}


