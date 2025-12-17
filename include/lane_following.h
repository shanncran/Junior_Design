#ifndef LANE_FOLLOWING_H
#define LANE_FOLLOWING_H

#include <sensor.h> 
#include <motor.h>

enum LaneSearchStep {
    STEP_LEFT1,
    STEP_LEFT2,
    STEP_RIGHT1,
    STEP_RIGHT2,
    STEP_RESET,
    STEP_BACKWARD,
    STEP_FOUND,
    WALL
};

extern int SPEED;




void lane_following();

#endif