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
const int enable_L = 6;
const int enable_R = 11;

int motorspeed_L = 150;
int motorspeed_R = 100;

int speed_ratio = 1;

void turn(int speedL, int speedR);
void drive(int speed);
void motor_init();

#endif
