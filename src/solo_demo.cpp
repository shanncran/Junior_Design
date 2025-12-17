#include <solo_demo.h>

//unsigned long previousMillis = 0;
//unsigned long currentMillis = 0;
unsigned long prevMillis = 0;

void demo() {
    
    //STAGE 1: Towards wall
   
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
    while (not (millis() - prevMillis >= 40)) {} //drive forward amount once hit red
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= 450)) {} //turn amount once hit red 
    //delay(1200);  
    stopMotors();
    digitalWrite(calibration_LED, LOW);
    // delay(2000);

    //STAGE 3: RED LANE FOLLOWING
    
    SPEED = 50;

    prevMillis = millis();
    while (not (millis() - prevMillis >= 7000)) { //needs to not sense wall while getting around this turn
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
    stopMotors();

    driveBackward(SPEED);
    prevMillis = millis();
    while (not (millis() - prevMillis >= 400)) {}


    //STAGE 4: LOOK FOR YELLOW
    
    turnLeft(SPEED);
    prevMillis = millis();
    while (not (millis() - prevMillis >= 1300)) {} //turn left
    stopMotors();

    while(not (color_loop() == YELLOW)) {
        driveForward(SPEED);
        digitalWrite(calibration_LED, LOW);
    }

    prevMillis = millis(); 
    while (not (millis() - prevMillis >= 700)) {} //drive forward amount once hit yellow
    stopMotors();
    digitalWrite(calibration_LED, HIGH);

    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= 1700)) {} //turn amount once hit yellow 
    //stopMotors();
    digitalWrite(calibration_LED, LOW);

    //STAGE 5: YELLOW LANE FOLLOWING

    SPEED = 50;
    
    prevMillis = millis();
    while (not (millis() - prevMillis >= 5000)) { //beginning of yellow lane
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

    // prevMillis = millis();
    // driveBackward(SPEED);
    // while (not (millis() - prevMillis >= 600)) {} //backwards
    // stopMotors();
    
    prevMillis = millis();
    turnLeft(SPEED);
    while (not (millis() - prevMillis >= 1750)) {} //turn left
    stopMotors();

    // prevMillis = millis();
    // driveForward(SPEED);
    // while (not (millis() - prevMillis >= 2000)) {} //backwards
    // stopMotors();

    while (!wall) {
        driveForward(SPEED);
        if(dis_loop() < 1010) {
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