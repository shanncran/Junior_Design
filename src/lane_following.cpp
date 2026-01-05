#include <lane_following.h>

unsigned long previousMillis = 0;
unsigned long currentMillis = 0;
unsigned long previousTurnMillis = 0;
int dis = 0;
int SPEED = 65;

LaneSearchStep state = STEP_LEFT1; //starts in step 1

int TURN_TIME = 325;  
int LEFT_TURN_MULTIPLIER = 1.1;
int RIGHT_TURN_MULTIPLIER = 1.6;
int RESET_MULTIPLIER = 1.2;
int BACKWARD_MULTIPLIER = 1.7;

/* Function: lane_following()
** Use: allows the bot to follow a color line using the color sensor. Gets called repeatedly when lane following is needed
** Notes: a state machine was implemented as if-else statements, due to unknown Arduino issues */
void lane_following() {
    currentMillis = millis(); //used for timing

    if (state == STEP_LEFT1) {
        turnLeft(SPEED);
            if (currentMillis - previousTurnMillis >= LEFT_TURN_MULTIPLIER * TURN_TIME) {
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
        turnLeft(SPEED);
            if (currentMillis - previousTurnMillis >= LEFT_TURN_MULTIPLIER * TURN_TIME) {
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
        turnRight(SPEED);
            if (currentMillis - previousTurnMillis >= RIGHT_TURN_MULTIPLIER * TURN_TIME) {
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
        turnRight(SPEED);
            if (currentMillis - previousTurnMillis >= RIGHT_TURN_MULTIPLIER * TURN_TIME) {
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
        turnLeft(SPEED);
            if (currentMillis - previousTurnMillis >= RESET_MULTIPLIER * TURN_TIME) {
                previousTurnMillis = currentMillis;
                stopMotors();
                state = STEP_BACKWARD;
            }       
    }
    else if (state == STEP_BACKWARD) {
        driveBackward(SPEED);
            // MAYBE CHNAGE TIME HERE TEEHEE
            if (currentMillis - previousTurnMillis >= BACKWARD_MULTIPLIER * TURN_TIME) {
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
        //slightLeft(SPEED); //TEMP only for demo2
        driveForward(SPEED);
        Color d = color_loop();
        if (d == BLACK) {
            stopMotors();
            previousTurnMillis = currentMillis;
            state = STEP_LEFT1;
        }
    }

}

