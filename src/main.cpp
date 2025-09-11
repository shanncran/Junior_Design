#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

// define variables for motor 1
const int fmotor_1 = 8;
const int bmotor_1 = 7;


// define variables for motor 2
const int fmotor_2 = 13;
const int bmotor_2 = 12;


// define PWM pin for H-Bridge enables
const int enable_1 = 6;
const int enable_2 = 11;


int motorspeed_1 = 69;
int motorspeed_2 = 150;


void setup() {
  // put your setup code here, to run once:
  //int result = myFunction(2, 3);
  pinMode(fmotor_1, OUTPUT);
  pinMode(bmotor_1, OUTPUT);
  pinMode(fmotor_2, OUTPUT);
  pinMode(bmotor_2, OUTPUT);
  pinMode(enable_1, OUTPUT);
  pinMode(enable_2, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // Analog write
  analogWrite(enable_1, motorspeed_1);
  analogWrite(enable_2, motorspeed_2);


  // digital write
  digitalWrite(fmotor_1, HIGH);
  digitalWrite(fmotor_2, HIGH);


}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}