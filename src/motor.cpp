#include <motor.h>

int motorspeed_L = 150;
int motorspeed_R = 100;
int speed_ratio = 1;

void drive(int speed) {
  int speedL, speedR; //converts speed to speed1 & speed2 with ratio
  speedL = speed * speed_ratio;
  analogWrite(enable_L, speedL);
  analogWrite(enable_R, speed);
}

void turn(int speedL, int speedR){
  analogWrite(enable_L, speedL);
  analogWrite(enable_R, speedR);
}

void motor_init(){
  pinMode(fmotor_L, OUTPUT);
  pinMode(bmotor_L, OUTPUT);
  pinMode(fmotor_R, OUTPUT);
  pinMode(bmotor_R, OUTPUT);
  pinMode(enable_L, OUTPUT);
  pinMode(enable_R, OUTPUT);
  digitalWrite(fmotor_L, HIGH);
  digitalWrite(fmotor_R, HIGH);
}