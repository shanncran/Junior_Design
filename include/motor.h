#ifndef MOTOR_H
#define MOTOR_H
#include <Arduino.h>

// define variables for motor 1 (left)
const int fmotor_L = 6; // was 8 now 6
const int bmotor_L = 7;

// define variables for motor 2 (right)
const int fmotor_R = 11; // was 13 now 11
const int bmotor_R = 12;

// define PWM pin for H-Bridge enables
const int enable_L = 9; // was 6 now 9
const int enable_R = 10; // was 11 now 10

extern int motorspeed_L;
extern int motorspeed_R;
extern int speed_ratio;

extern bool forwards;

void turn(int speedL, int speedR);
void drive(int speed);
void motor_init();

#endif
