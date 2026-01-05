#ifndef SENSOR_H
#define SENSOR_H
#include <Arduino.h>

#define numSamples 20
#define color_intensity_in A4
#define green_on 2
#define red_on 3
#define blue_on 4
#define dist_intensity_in A0
#define infrared 2
#define calibration_button 13
#define calibration_LED 1

enum Color {
    BLACK,
    YELLOW,
    BLUE,
    RED
};

extern int redR, redG, redB;
extern int yellowR, yellowG, yellowB;
extern int blueR, blueG, blueB;
extern int blackR, blackG, blackB;
extern int wall_lim;

struct RGBvals {
    int R;
    int G;
    int B;
};

Color color_loop();
Color color_sense(int r, int b, int g);
int read_avg(int intensity_in); // read average function
int sensor_init();
int dis_loop();
void flash_LED();

#endif