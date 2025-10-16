#ifndef SENSOR_H
#define SENSOR_H
#include <Arduino.h>
#include <color.h>
#include <distance.h>
#define numSamples 20

int read_avg(int intensity_in); // read average function
int sensor_init();
#endif