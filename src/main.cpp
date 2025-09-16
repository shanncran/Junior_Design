#include <Arduino.h>

// define variables for motor 1
const int fmotor_1 = 8;
const int bmotor_1 = 7;


// define variables for motor 2
const int fmotor_2 = 13;
const int bmotor_2 = 12;


// define PWM pin for H-Bridge enables
const int enable_1 = 6;
const int enable_2 = 11;


int motorspeed_1 = 150;
int motorspeed_2 = 100;

void turn(int speed1, int speed2);


void setup(){
  pinMode(fmotor_1, OUTPUT);
  pinMode(bmotor_1, OUTPUT);
  pinMode(fmotor_2, OUTPUT);
  pinMode(bmotor_2, OUTPUT);
  pinMode(enable_1, OUTPUT);
  pinMode(enable_2, OUTPUT);

  digitalWrite(fmotor_1, HIGH);
  digitalWrite(fmotor_2, HIGH);
}


void loop(){
  // Analog write
  // analogWrite(enable_1, motorspeed_1);
  // analogWrite(enable_2, motorspeed_2);


  // digital write
  // digitalWrite(fmotor_1, HIGH);
  // digitalWrite(fmotor_2, HIGH);

  //delay(1000);

  turn(80, 150);
   
  delay(3000);

  turn(150, 80);

  delay(3000);
}

void turn(int speed1, int speed2){
  analogWrite(enable_1, speed1);
  analogWrite(enable_2, speed2);
}