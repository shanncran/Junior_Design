#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <sensor.h>

extern int CYCLES;

RGBvals averageColor();
RGBvals colorRead();
void calibrateColor();





#endif