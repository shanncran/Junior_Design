#include <partner_demo.h>

unsigned long prevDMillis = 0;
bool phase_2 = false;
bool bot2_return = false;
bool wall = false;
bool red_found = false;

int WALL_DIS = 930;

int TURN1 = 1750;
int FORWARD_BEFORE_RED = 3000;
int RED_TURN = 700;
int SENSOR_OFF_R = 4500;
int POST_RED_WALL_BACKUP = 400;
int TURN_TO_YELLOW = 1500;
int FORWARD_BEFORE_YELLOW = 500;
int YELLOW_FORWARD = 1000;
int TURN_AFTER_YELLOW = 1400;
int SENSOR_OFF_Y = 5000;
int TURN_TO_END = 1450;

void phase1() {
    
    SPEED = 55;
    
    flash_LED();
    clientSend("signal");
    
    //STAGE 1: Towards wall
   
    wall = false;
    driveForward(SPEED);
    while (!wall) {
        if(dis_loop() < WALL_DIS) {
            wall = true;
        }
    }

    wall = false;
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevDMillis = millis();
    turnRight(SPEED);
    while (not (millis() - prevDMillis >= TURN1)) {} //FIRST TURN   
    stopMotors();
    
    //STAGE 2: BACK TO START

    SPEED = 50;

    digitalWrite(calibration_LED, HIGH);

    prevDMillis = millis();
    driveForward(SPEED);

    while (!red_found) {
        loop_websocket();
    }

    digitalWrite(calibration_LED, LOW);

    for (int i = 0; i < 2; i++) {
        while(not (color_loop() == RED || color_loop() == YELLOW || color_loop() == BLUE)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
        }
    }

    digitalWrite(calibration_LED, HIGH);


    prevDMillis = millis(); 
    while (not (millis() - prevDMillis >= 40)) {} //drive forward amount once hit red
    stopMotors();


    prevDMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevDMillis >= RED_TURN)) {} //turn amount once hit red 
    stopMotors();
    digitalWrite(calibration_LED, LOW);

    //STAGE 3: RED LANE FOLLOWING

    clientSend("F79721857DC5.red lane found");
    
    SPEED = 50;

    prevDMillis = millis();
    while (not (millis() - prevDMillis >= SENSOR_OFF_R)) { //needs to not sense wall while getting around this turn
        lane_following();
    }

    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();

    driveBackward(SPEED);
    prevDMillis = millis();
    while (not (millis() - prevDMillis >= POST_RED_WALL_BACKUP)) {}


    //STAGE 4: LOOK FOR YELLOW
    
    turnLeft(SPEED);
    prevDMillis = millis();
    while (not (millis() - prevDMillis >= TURN_TO_YELLOW)) {} //turn left
    stopMotors();

    digitalWrite(calibration_LED, LOW);

    prevDMillis = millis();
    driveForward(SPEED);
    while (not (millis() - prevDMillis >= FORWARD_BEFORE_YELLOW)) {}
    digitalWrite(calibration_LED, HIGH);



    while(not (color_loop() == RED || color_loop() == YELLOW || color_loop() == BLUE)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevDMillis = millis(); 
    while (not (millis() - prevDMillis >= YELLOW_FORWARD)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevDMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevDMillis >= TURN_AFTER_YELLOW)) {} //turn amount once hit yellow 
    digitalWrite(calibration_LED, LOW);

    stopMotors();


    while(!phase_2){
        loop_websocket();
    }
    flash_LED();
    clientSend("signal");
    phase2();
}

void phase2() {
    wall = false;

    //STAGE 5: YELLOW LANE FOLLOWING

    SPEED = 50;
    digitalWrite(calibration_LED, HIGH);
    prevDMillis = millis();
    while (not (millis() - prevDMillis >= SENSOR_OFF_Y)) { //beginning of yellow lane
        lane_following();
    }
    digitalWrite(calibration_LED, LOW);
    
    while (!wall) { //look for wall
        lane_following();
        loop_websocket();
        if(dis_loop() < WALL_DIS) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);

    prevDMillis = millis();
    driveBackward(SPEED);
    while (not (millis() - prevDMillis >= 600)) {} //backwards
    stopMotors();
    
    prevDMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevDMillis >= TURN_TO_END)) {} //turn left
    stopMotors();

    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < WALL_DIS) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);

    flash_LED();
    clientSend("signal");
    stopMotors();
    clientSend("F79721857DC5.returned");

    while(!bot2_return){
        loop_websocket();
    }
    flash_LED();
    clientSend("signal");

    delay(2000);
}