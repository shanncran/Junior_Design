// current color = known
// array : previous detect
// continuouslky sense as you move,
// compare to set values, keep dirving until read doesnt match laast known
// stop
#include <lane_following.h>

unsigned long previousMillis = 0;
unsigned long currentMillis = 0;
unsigned long previousTurnMillis = 0;
int turn_time = 300;  
int wall_lim = 900;
int dis = 0;

LaneSearchStep state = STEP_LEFT1;

void lane_following() {
    currentMillis = millis();
    //Serial.println(state);
    // dis = dis_loop();
    // Serial.println("stuck distance");
    // if (dis < wall_lim) {
    //     state = WALL;
    // }

    // Color d = color_loop();
    //     while (d == YELLOW) {
    //         stopMotors();
    //         d = color_loop();
    //     }
    

    if (state == STEP_LEFT1) {
        turnLeft(55);
            if (currentMillis - previousTurnMillis >= 1.1*turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_LEFT2;
                } else {
                    state = STEP_FOUND; 
                }
            }       
    }
    else if (state == STEP_LEFT2) {
        turnLeft(55);
            if (currentMillis - previousTurnMillis >= 1.1*turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RIGHT1;
                } else {
                    state = STEP_FOUND;
                }
            }    

    }
    else if (state == STEP_RIGHT1) {
        turnRight(55);
            if (currentMillis - previousTurnMillis >= 2.3 * turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RIGHT2;
                } else {
                    state = STEP_FOUND;
                }
            }    
    }
    else if (state == STEP_RIGHT2) {
        turnRight(55);
            if (currentMillis - previousTurnMillis >= 2.3 *turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RESET;
                } else {
                    state = STEP_FOUND;
                }
            }    
    }
    else if (state == STEP_RESET) {
        turnLeft(55);
            if (currentMillis - previousTurnMillis >= 1.1* turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                state = STEP_BACKWARD;
            }       
    }
    else if (state == STEP_BACKWARD) {
        driveBackward(55);
            // MAYBE CHNAGE TIME HERE TEEHEE
            if (currentMillis - previousTurnMillis >= 1.7*turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                // if moving backwards doesnt help, try again bvruh idk
                if (d == BLACK) {
                    state = STEP_LEFT1;
                }else {
                    state = STEP_FOUND;
                }
            }    
    }
    else if (state == STEP_FOUND) {
        driveForward(55);
        Color d = color_loop();
        if (d == BLACK) {
            stopMotors();
            previousTurnMillis = currentMillis;
            state = STEP_LEFT1;
        }
    }
    else if (state == WALL) {
        //Serial.println("here"); 
        previousTurnMillis = currentMillis;
        //state = WALL;
        //Serial.println("entered");
        stopMotors();
    }

}

