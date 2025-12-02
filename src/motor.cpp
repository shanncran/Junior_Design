#include <motor.h>
//#include <cstdlib>  // For integer abs()

int motorspeed_L = 150;
int motorspeed_R = 100;
int speed_ratio = 1;
int turn90_time = 320;  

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
    analogWrite(enable_L, speed);
    rightWheelForward();
    analogWrite(enable_R, speed);
}

void turnRight(int speed) {
    leftWheelForward();
    analogWrite(enable_L, speed);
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

// delay may be blocking, consider systick
void turnLeft90() {
    turnLeft(150);
    delay(turn90_time);
    stopMotors();
}

void turnRight90() {
    turnRight(150);
    delay(turn90_time);
    stopMotors();
}

void driveForward(int speed) {
    leftWheelForward();
    analogWrite(enable_L, speed);
    rightWheelForward();
    analogWrite(enable_R, speed);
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

/*
Drives bot in a straight line
Input negative speed values to go backwards
*/
// void drive(int speed) {
//   int speedL, speedR; //converts speed to speed1 & speed2 with ratio
//   if ((speed < 0) && (forwards == true)) { //switches to backwards
//     digitalWrite(fmotor_L, LOW);
//     digitalWrite(fmotor_R, LOW);
//     digitalWrite(bmotor_L, HIGH);
//     digitalWrite(bmotor_R, HIGH);
//     forwards = false;
//   }
//   if ((speed > 0) && (forwards = false)) { //switches to forwards
//     digitalWrite(bmotor_L, LOW);
//     digitalWrite(bmotor_R, LOW);
//     digitalWrite(fmotor_L, HIGH);
//     digitalWrite(fmotor_R, HIGH);
//     forwards = true;
//   }
//   speedR = abs(speed);
//   speedL = speedR * speed_ratio;
//   analogWrite(enable_L, speedL);
//   analogWrite(enable_R, speedR);
// }

