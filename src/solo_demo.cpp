#include <solo_demo.h>

//unsigned long previousMillis = 0;
//unsigned long currentMillis = 0;
unsigned long prevMillis = 0;

int WALL_DIS_S = 1010;
int FIRST_TURN_S = 1150;
int DRIVE_FOWARD_AFTER_RED_S = 40;
int TURN_AFTER_RED_S = 450;
int RED_DIS_SENSOR_OFF_S = 7000;
int BACKWARDS_S = 400;
int TURN_TO_YELLOW_S = 1300;
int DRIVE_FORWARD_AFTER_YELLOW_S = 700;
int TURN_AFTER_YELLOW_S = 1700;
int YELLOW_DIS_SENSOR_OFF_S = 5000;
int BACKWARDS2_S = 0;
int TURN_TO_END_S = 1750;


void demo() {
    
    //STAGE 1: Towards wall
   
    bool wall = false;
    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < WALL_DIS_S) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis = millis();
    turnRight(SPEED);
    while (not (millis() - prevMillis >= 1150)) {} //FIRST TURN
    prevMillis = millis();    
    stopMotors();
    
    //STAGE 2: BACK TO START

    SPEED = 55;
    
    while(not (color_loop() == RED)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }
    while(not (color_loop() == RED)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevMillis = millis(); 
    while (not (millis() - prevMillis >= DRIVE_FOWARD_AFTER_RED_S)) {} //drive forward amount once hit red
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= TURN_AFTER_RED_S)) {} //turn amount once hit red  
    stopMotors();
    digitalWrite(calibration_LED, LOW);

    //STAGE 3: RED LANE FOLLOWING
    
    SPEED = 50;

    prevMillis = millis();
    while (not (millis() - prevMillis >= RED_DIS_SENSOR_OFF_S)) { //needs to not sense wall while getting around this turn
        lane_following();
    }

    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS_S) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();

    driveBackward(SPEED);
    prevMillis = millis();
    while (not (millis() - prevMillis >= BACKWARDS_S)) {}


    //STAGE 4: LOOK FOR YELLOW
    
    turnLeft(SPEED);
    prevMillis = millis();
    while (not (millis() - prevMillis >= TURN_TO_YELLOW_S)) {} //turn left
    stopMotors();

    while(not (color_loop() == YELLOW)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevMillis = millis(); 
    while (not (millis() - prevMillis >= DRIVE_FORWARD_AFTER_YELLOW_S)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= TURN_AFTER_YELLOW_S)) {} //turn amount once hit yellow 
    digitalWrite(calibration_LED, LOW);

    //STAGE 5: YELLOW LANE FOLLOWING

    SPEED = 50;
    
    prevMillis = millis();
    while (not (millis() - prevMillis >= YELLOW_DIS_SENSOR_OFF_S)) { //beginning of yellow lane
        lane_following();
    }
    
    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS_S) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, LOW);

    prevMillis = millis();
    driveBackward(SPEED);
    while (not (millis() - prevMillis >= BACKWARDS2_S)) {} //backwards
    stopMotors();
    
    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= TURN_TO_END_S)) {} //turn left
    stopMotors();

    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < WALL_DIS_S) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);

    stopMotors();
    delay(2000);



}