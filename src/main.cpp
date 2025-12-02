#include <motor.h>
#include <sensor.h>
#include <distance.h>
#include <color.h>

unsigned long previousMillis = 0;
const long interval = 1000; 
int motor = 0;

void setup() {
  motor_init();      // [`motor_init`](src/motor.cpp)
  // sensor_init();     // [`sensor_init`](src/sensor.cpp)
}

void loop(){
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    if (motor == 0){
      motor = 1;
      driveForward(150);
    } else {
      motor = 0;
      stopMotors();
    }
  }
}


