#include <lane_following.h>
#include <calibration.h>
#include <solo_demo.h>
#include <solo_demo2.h>

void setup() {
  motor_init();      // [`motor_init`](src/motor.cpp)
  sensor_init();     // [`sensor_init`](src/sensor.cpp)

}

void loop(){

  //dis_loop();

  bool calibration_done = false;
  while (not calibration_done) {
    if (digitalRead(calibration_button) == LOW) { //button pressed
      calibrateColor();
      calibration_done = true;
    } 
  }

  demo2();

  // while (1) {
  //     lane_following();    
  // }
  //dis_loop();
}
