#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>

// define variables for motor 1 (left)
const int fmotor_L = 8;
const int bmotor_L = 7;

// define variables for motor 2 (right)
const int fmotor_R = 13;
const int bmotor_R = 12;

// define PWM pin for H-Bridge enables
const int enable_L = 11;
const int enable_R = 6;

extern int motorspeed_L;
extern int motorspeed_R;
extern int speed_ratio;

void driveForward(int speed);
void driveBackward(int speed);
void leftWheelForward();
void leftWheelBackward();
void rightWheelForward();
void rightWheelBackward();
void turnLeft(int speed);
void turnRight(int speed);
void stopMotors();
void turnLeft90();
void turnRight90();
void drive(int speed);
void motor_init();
#endif
