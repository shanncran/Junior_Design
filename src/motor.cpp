#include <motor.h>
//#include <cstdlib>  // For integer abs()

int motorspeed_L = 150;
int motorspeed_R = 100;
int speed_ratio = 1;
bool forwards = true;

void drive(int speed) {
    digitalWrite(bmotor_L, LOW);
    digitalWrite(bmotor_R, LOW);
    digitalWrite(fmotor_L, HIGH);
    digitalWrite(fmotor_R, HIGH);
    analogWrite(enable_L, speed);
    analogWrite(enable_R, speed);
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