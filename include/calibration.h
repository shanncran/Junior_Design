#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <sensor.h>
#include <motor.h>
#include <lane_following.h>

extern int CYCLES;

RGBvals averageColor();
RGBvals colorRead();
void calibrateColor();

#endif