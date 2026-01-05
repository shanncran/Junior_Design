#include <lane_following.h>
#include <calibration.h>
#include <solo_demo.h>
#include <solo_demo2.h>
#include <partner_demo.h>
#include <partner_demo2.h>
#include <websocket.h>

void setup() {
  motor_init();      
  sensor_init();     
  setup_websocket();
}

void loop(){

  //color sensor calibration script
  bool calibration_done = false;
  while (not calibration_done) {
    if (digitalRead(calibration_button) == LOW) { //button pressed
      calibrateColor();
      calibration_done = true;
    } 
  }

  /* UNCOMMENT THE LINE FOR THE CORRESPONDING DEMO */
  
  demo(); //solo demo 1
  //demo2(); //solo demo 2
  //phase1(); //partner demo 1
  //phase1_2(); //partner demo 2

}
