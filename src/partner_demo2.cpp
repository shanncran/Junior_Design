#include <partner_demo2.h>

unsigned long prevDMillis2 = 0;
bool start_demo2 = false;
bool bot1_return = false;
bool blue_found = false;

int WALL_DIS_2 = 980;

int TURN1_2 = 1200;
int BLUE_FORWARD_2 = 500;
int BLUE_TURN_2 = 1800;
int SENSOR_OFF_B_2 = 3000;
int BACKWARDS_2 = 500;
int TURN2_2 = 1300;
int YELLOW_FORWARD_2 = 0;
int TURN3_2 = 1700;
int SENSOR_OFF_Y_2 = 0;
int TURN4_2 = 1850;

void phase1_2() {
    while(!start_demo2){
        loop_websocket();
    }
    flash_LED();
    
    //STAGE 1: Towards wall
   
    digitalWrite(calibration_LED, HIGH);

    wall = false;
    driveForward(SPEED);
    while (!wall) {
        if(dis_loop() < WALL_DIS_2) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();
    digitalWrite(calibration_LED, LOW);

    prevDMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevDMillis2 >= TURN1_2)) {} //FIRST TURN
    prevDMillis2 = millis();    
    stopMotors();
    
    //STAGE 2: BACK TO START

    SPEED = 50;

    driveForward(SPEED);
    digitalWrite(calibration_LED, HIGH);
    while (!blue_found) {
        loop_websocket();
    }
    digitalWrite(calibration_LED, LOW);
    
    while(not ((color_loop() == RED || color_loop() == YELLOW || color_loop() == BLUE))) {
        driveForward(SPEED);
    }
    
    digitalWrite(calibration_LED, HIGH);
    prevDMillis2 = millis(); 
    while (not (millis() - prevDMillis2 >= BLUE_FORWARD_2)) {} //drive forward amount once hit blue
    stopMotors();
    
    prevDMillis2 = millis();
    turnRight(SPEED);
    while (not (millis() - prevDMillis2 >= BLUE_TURN_2)) {} //turn amount once hit blue

    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    //STAGE 3: BLUE LANE FOLLOWING

    clientSend("F79721857DC5.blue lane found");
    flash_LED();
    
    SPEED = 50;

    driveForward(SPEED);
    prevDMillis2 = millis();
    while (not (millis() - prevDMillis2 >= SENSOR_OFF_B_2)) { //needs to not sense wall while getting around this turn
        lane_following();
    }

    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS_2) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();

    driveBackward(SPEED);
    prevDMillis2 = millis();
    while (not (millis() - prevDMillis2 >= BACKWARDS_2)) {}

    SPEED = 50;


    //STAGE 4: LOOK FOR YELLOW
    
    turnRight(SPEED);
    prevDMillis2 = millis();
    while (not (millis() - prevDMillis2 >= TURN2_2)) {} //turn right
    stopMotors();

    while(not ((color_loop() == RED || color_loop() == YELLOW || color_loop() == BLUE))) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevDMillis2 = millis(); 
    while (not (millis() - prevDMillis2 >= YELLOW_FORWARD_2)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevDMillis2 = millis();
    turnRight(SPEED);
    while (not (millis() - prevDMillis2 >= TURN3_2)) {} //turn amount once hit yellow 
    stopMotors();
    digitalWrite(calibration_LED, LOW);


    phase2_2();
}

void phase2_2(){
    //STAGE 5: YELLOW LANE FOLLOWING

    while(!bot1_return){
        loop_websocket();
    }

    wall = false;

    SPEED = 50;
    
    prevDMillis2 = millis();
    while (not (millis() - prevDMillis2 >= SENSOR_OFF_Y_2)) { //beginning of yellow lane
        lane_following();
    }
    
    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS_2) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, LOW);
    
    prevDMillis2 = millis();
    turnRight(SPEED);
    while (not (millis() - prevDMillis2 >= TURN4_2)) {} //turn left
    stopMotors();

    driveForward(SPEED);
    
    while (!wall) {
        if(dis_loop() < WALL_DIS_2) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);

    stopMotors();
    flash_LED();
    clientSend("F79721857DC5.returned");
    delay(2000);
}
