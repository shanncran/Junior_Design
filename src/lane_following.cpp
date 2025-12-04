// current color = known
// array : previous detect
// continuouslky sense as you move,
// compare to set values, keep dirving until read doesnt match laast known
// stop
#include <color.h>
#include <sensor.h> 
#include <motor.h>

// mini state macgine 
#define STATE_FOUND_COLOR 0 // when we are on red, yellow, or blue
#define STATE_SEARCHING_COLOR 1 // on black

int current_state = STATE_SEARCHING_COLOR;

void lane_following() {
    switch (current_state){
        case STATE_FOUND_COLOR:
            drive(10);
            
            break;
        case STATE_SEARCHING_COLOR:
            //turning will be happening later
            drive(0);

            break;

        default:
            // error
            break;  
    }
}

void find_lane(){
    turnLeft90();
}