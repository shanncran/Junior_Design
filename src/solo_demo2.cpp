#include <solo_demo.h>

//unsigned long previousMillis = 0;
//unsigned long currentMillis = 0;
unsigned long prevMillis2 = 0;

void demo2() {
    
    //STAGE 1: Towards wall
   
    digitalWrite(calibration_LED, LOW);

    bool wall = false;
    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < 1010) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis2 = millis();
    turnRight(SPEED);
    while (not (millis() - prevMillis2 >= 1400)) {} //FIRST TURN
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
    while (not (millis() - prevMillis2 >= 1500)) {} //drive forward amount once hit blue
    stopMotors();
    
    digitalWrite(calibration_LED, LOW);
    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= 1800)) {} //turn amount once hit blue

    stopMotors();
    digitalWrite(calibration_LED, HIGH);
    // delay(2000);

    //STAGE 3: BLUE LANE FOLLOWING
    
    SPEED = 50;

    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= 10000)) { //needs to not sense wall while getting around this turn
        //turnLeft(SPEED);
        lane_following();
    }

    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        turnLeft(SPEED);
        lane_following();
        if(dis_loop() < 1010) {
            wall = true;
        }
    }
    wall = false;
    stopMotors();

    driveBackward(SPEED);
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= 500)) {}

    SPEED = 50;


    //STAGE 4: LOOK FOR YELLOW
    
    turnLeft(SPEED);
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= 1300)) {} //turn left
    stopMotors();

    while(not (color_loop() == YELLOW)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevMillis2 = millis(); 
    while (not (millis() - prevMillis2 >= 700)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= 1700)) {} //turn amount once hit yellow 
    //stopMotors();
    digitalWrite(calibration_LED, LOW);

    //STAGE 5: YELLOW LANE FOLLOWING

    SPEED = 50;
    
    prevMillis2 = millis();
    while (not (millis() - prevMillis2 >= 5000)) { //beginning of yellow lane
        lane_following();
    }
    
    digitalWrite(calibration_LED, HIGH);
    while (!wall) { //look for wall
        lane_following();
        if(dis_loop() < 1010) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, LOW);

    // prevMillis2 = millis();
    // driveBackward(SPEED);
    // while (not (millis() - prevMillis2 >= 600)) {} //backwards
    // stopMotors();
    
    prevMillis2 = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis2 >= 1950)) {} //turn left
    stopMotors();

    // prevMillis2 = millis();
    // driveForward(SPEED);
    // while (not (millis() - prevMillis2 >= 2000)) {} //backwards
    // stopMotors();

    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < 990) {
            wall = true;
        }
    }
    wall = false;
    digitalWrite(calibration_LED, HIGH);


    //digitalWrite(calibration_LED, LOW);
    // wall = false;
    stopMotors();
    delay(2000);



}