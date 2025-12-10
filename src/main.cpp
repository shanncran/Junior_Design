#include <lane_following.h>

void setup() {
  motor_init();      // [`motor_init`](src/motor.cpp)
  sensor_init();     // [`sensor_init`](src/sensor.cpp)
}

void loop(){
  // lane_following();
  // driveForward(10);

  Serial.print("L: ");
  Serial.print(analogRead(enable_L));
  Serial.print("  R: ");
  Serial.println(analogRead(enable_R));

  leftWheelForward();
  rightWheelForward();
  analogWrite(11, 10);   // left motor PWM
  analogWrite(6, 10);    // right motor PWM
  delay(2000);

  analogWrite(11, 100);
  analogWrite(6, 100);
  delay(2000);

  analogWrite(11, 200);
  analogWrite(6, 200);
  delay(2000);

}


