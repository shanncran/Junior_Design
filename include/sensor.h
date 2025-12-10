#ifndef SENSOR_H
#define SENSOR_H
#include <Arduino.h>

#define numSamples 20
#define color_intensity_in A4
#define green_on 2
#define red_on 3
#define blue_on 4
#define dist_intensity_in A5
#define infrared 2

enum Color {
    BLACK,
    YELLOW,
    BLUE,
    RED
};

Color color_loop();
Color color_sense(int r, int b, int g);
int read_avg(int intensity_in); // read average function
int sensor_init();
void dis_loop();

#endif