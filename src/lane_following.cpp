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

LaneSearchStep state = STEP_LEFT1;

// lane following needs to be called in a loop
void lane_following() {
    currentMillis = millis();
    
    switch(state){
        case STEP_LEFT1:
            // Serial.print(state);
            turnLeft(65);
            if (currentMillis - previousTurnMillis >= turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_LEFT2;
                } else {
                    state = STEP_FOUND;
                }
            }
            break;

        case STEP_LEFT2:
            turnLeft(65);
            if (currentMillis - previousTurnMillis >= turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RIGHT1;
                } else {
                    state = STEP_FOUND;
                }
            }

            break;       

        case STEP_RIGHT1:
            turnRight(65);
            if (currentMillis - previousTurnMillis >= 2.2 * turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RIGHT2;
                } else {
                    state = STEP_FOUND;
                }
            }

            break;

        case STEP_RIGHT2:

            turnRight(65);
            if (currentMillis - previousTurnMillis >= turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                Color d = color_loop();
                if (d == BLACK) {
                    state = STEP_RESET;
                } else {
                    state = STEP_FOUND;
                }
            }   
            
            break;
        case STEP_RESET:
            turnLeft(65);
            if (currentMillis - previousTurnMillis >= 2* turn_time) {
                previousTurnMillis = currentMillis;
                stopMotors();
                state = STEP_BACKWARD;
            }   
            break;

        case STEP_BACKWARD:
            driveBackward(65);
            // MAYBE CHNAGE TIME HERE TEEHEE
            if (currentMillis - previousTurnMillis >= turn_time) {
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
            break;

        case STEP_FOUND:
            // Serial.print(state);

            driveForward(65);
            Color d = color_loop();
            if (d == BLACK) {
                stopMotors();
                previousTurnMillis = currentMillis;
                state = STEP_LEFT1;
            }
            break;

    }
}

