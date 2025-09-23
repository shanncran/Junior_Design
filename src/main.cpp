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

//function declarations
void turn(int speedL, int speedR);
void drive(int speed);

void setup(){
  pinMode(fmotor_L, OUTPUT);
  pinMode(bmotor_L, OUTPUT);
  pinMode(fmotor_R, OUTPUT);
  pinMode(bmotor_R, OUTPUT);
  pinMode(enable_L, OUTPUT);
  pinMode(enable_R, OUTPUT);

  digitalWrite(fmotor_L, HIGH);
  digitalWrite(fmotor_R, HIGH);
}


void loop(){
  // Analog write
  // analogWrite(enable_1, motorspeed_1);
  // analogWrite(enable_2, motorspeed_2);


  // digital write
  // digitalWrite(fmotor_1, HIGH);
  // digitalWrite(fmotor_2, HIGH);

  //delay(1000);

  drive(250);

  // turn(200, 200);
   
  // delay(3000);

  // turn(150, 150);

  // delay(3000);
}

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