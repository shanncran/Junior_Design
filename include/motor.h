#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>

// define variables for motor 1 (left)
const int fmotor_L = 7;
const int bmotor_L = 8;

// define variables for motor 2 (right)
const int fmotor_R = 11;
const int bmotor_R = 12;

// define PWM pin for H-Bridge enables
const int enable_L = 10; // something i wring here
const int enable_R = 6;

const int LEFT_SHIFT = 10; //used to make forwards actually straight

void driveForward(int speed);
void slightLeft(int speed);
void driveBackward(int speed);
void leftWheelForward();
void leftWheelBackward();
void rightWheelForward();
void rightWheelBackward();
void turnLeft(int speed);
void turnRight(int speed);
void stopMotors();
void drive(int speed);
void motor_init();
#endif
