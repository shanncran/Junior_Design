#include <solo_demo.h>

//unsigned long previousMillis = 0;
//unsigned long currentMillis = 0;
unsigned long prevMillis2 = 0;

int WALL_DIS_S2 = 970;
int FIRST_TURN_S2 = 1400;
int FORWARDS_AFTER_BLUE_S2 = 1500;
int TURN_AFTER_BLUE_S2 = 1800;
int BLUE_DIS_SENSOR_OFF_S2 = 10000;
int BACKWARDS_S2 = 500;
int TURN_TO_YELLOW_S2 = 1400;
int FORWARDS_AFTER_YELLOW_S2 = 700;
int TURN_AFTER_YELLOW_S2 = 1700;
int YELLOW_DIS_SENSOR_OFF_S2 = 5000;
int BACKWARDS2_S2 = 0;
int TURN_TO_END_S2 = 1950;

void demo2() {
    
    //STAGE 1: Towards wall
   
    digitalWrite(calibration_LED, LOW);

    bool wall = false;
    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < WALL_DIS_S2) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis2 = millis();
    turnRight(SPEED);
    while (not (millis() - prevMillis2 >= FIRST_TURN_S2)) {} //FIRST TURN
    prevMillis2 = millis();    
    stopMotors();
    
    //STAGE 2: BACK TO START

    SPEED = 50;
    
    while(not (color_loop() == BLUE)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }
    while(not (color_loop() == BLUE)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }
    
    digitalWrite(calibration_LED, HIGH);
    prevMillis2 = millis(); 
    while (not (millis() - prevMillis2 >= FORWARDS_AFTER_BLUE_S2)) {} //drive forward amount once hit blue
    stopMotors();
    
    digitalWrite(calibration_LED, LOW);
    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= TURN_AFTER_BLUE_S2)) {} //turn amount once hit blue

    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    //STAGE 3: BLUE LANE FOLLOWING
    
    SPEED = 50;

    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= BLUE_DIS_SENSOR_OFF_S2)) { //needs to not sense wall while getting around this turn
        lane_following();
    }

    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        turnLeft(SPEED);
        lane_following();
        if(dis_loop() < WALL_DIS_S2) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();

    driveBackward(SPEED);
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= BACKWARDS_S2)) {}

    SPEED = 50;


    //STAGE 4: LOOK FOR YELLOW
    
    turnLeft(SPEED);
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= TURN_TO_YELLOW_S2)) {} //turn left
    stopMotors();

    while(not (color_loop() == YELLOW)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevMillis2 = millis(); 
    while (not (millis() - prevMillis2 >= FORWARDS_AFTER_YELLOW_S2)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= TURN_AFTER_YELLOW_S2)) {} //turn amount once hit yellow 
    digitalWrite(calibration_LED, LOW);

    //STAGE 5: YELLOW LANE FOLLOWING

    SPEED = 50;
    
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= YELLOW_DIS_SENSOR_OFF_S2)) { //beginning of yellow lane
        lane_following();
    }
    
    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < WALL_DIS_S2) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, LOW);

    prevMillis2 = millis();
    driveBackward(SPEED);
    while (not (millis() - prevMillis2 >= BACKWARDS2_S2)) {} //backwards
    stopMotors();
    
    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= TURN_TO_END_S2)) {} //turn left
    stopMotors();

    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < WALL_DIS_S2) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);

    stopMotors();
    delay(2000);



}