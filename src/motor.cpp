#include <motor.h>

void motor_init(){
  pinMode(fmotor_L, OUTPUT);
  pinMode(bmotor_L, OUTPUT);
  pinMode(fmotor_R, OUTPUT);
  pinMode(bmotor_R, OUTPUT);
  pinMode(enable_L, OUTPUT);
  pinMode(enable_R, OUTPUT);
  digitalWrite(fmotor_L, LOW);
  digitalWrite(bmotor_L, LOW);
  digitalWrite(fmotor_R, LOW);
  digitalWrite(bmotor_R, LOW);
  analogWrite(enable_L, 0);
  analogWrite(enable_R, 0);
}

// HELPER functions for wheel control
void leftWheelForward() { 
    digitalWrite(fmotor_L, LOW);
    digitalWrite(bmotor_L, HIGH);
}

void leftWheelBackward() { 
    digitalWrite(fmotor_L, HIGH);
    digitalWrite(bmotor_L, LOW);
}

void rightWheelForward() { 
    digitalWrite(fmotor_R, LOW);
    digitalWrite(bmotor_R, HIGH);
}

void rightWheelBackward() { 
    digitalWrite(fmotor_R, HIGH);
    digitalWrite(bmotor_R, LOW);
}

// instead of having just turn where u have to specify both speeds, make turnLeft and turnRight functions
void turnLeft(int speed) {
    leftWheelBackward();
    analogWrite(enable_L, speed - -5);
    rightWheelForward();
    analogWrite(enable_R, speed);
}

void turnRight(int speed) {
    leftWheelForward();
    analogWrite(enable_L, speed - -5);
    rightWheelBackward();
    analogWrite(enable_R, speed);
}

void stopMotors() {
    digitalWrite(fmotor_L, LOW);
    digitalWrite(bmotor_L, LOW);
    digitalWrite(fmotor_R, LOW);
    digitalWrite(bmotor_R, LOW);
    analogWrite(enable_L, 0);
    analogWrite(enable_R, 0);
}

void driveForward(int speed) {
    leftWheelForward();
    analogWrite(enable_L, speed);
    rightWheelForward();
    analogWrite(enable_R, speed + 5);
}

void driveBackward(int speed) {
    leftWheelBackward();
    analogWrite(enable_L, speed);
    rightWheelBackward();
    analogWrite(enable_R, speed);
}

void drive(int speed) {
    int pwm = abs(speed);

    if (speed > 0) {
        driveForward(pwm);
    } else if (speed < 0) {
        driveBackward(pwm);
    } else {
        stopMotors();
    }
}

void slightLeft(int speed){
    leftWheelForward();
    analogWrite(enable_L, speed);
    rightWheelForward();
    analogWrite(enable_R, speed + LEFT_SHIFT);
}

