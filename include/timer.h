#ifndef TIMER_H
#define TIMER_H

#include <Arduino.h>

// use cases: turning for lane following, 

unsigned long previousMillis = 0;
const long interval = 1000; 
int motor = 0;
unsigned long currentMillis = 0;

#endif