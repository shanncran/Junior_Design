#include <calibration.h>

int cycles = 20;

//calibrates colors in Red, yellow, blue, black order
void calibrateColor() {
    redR = 0; redG = 0; redB = 0;
    yellowR = 0; yellowG = 0; yellowB = 0;
    blueR = 0; blueG = 0; blueB = 0;
    blackR = 0; blackG = 0; blackB = 0;

    digitalWrite(calibration_LED, HIGH);
    delay(200);                       // brief flash
    digitalWrite(calibration_LED, LOW);
    delay(3000);

    //red
    RGBvals curr = averageColor();
    redR = curr.R;
    redG = curr.G;
    redB = curr.G;

    digitalWrite(calibration_LED, HIGH);
    delay(200);                       // brief flash
    digitalWrite(calibration_LED, LOW);
    delay(3000);

    //yellow
    curr = averageColor();
    yellowR = curr.R;
    yellowG = curr.G;
    yellowB = curr.G;

    digitalWrite(calibration_LED, HIGH);
    delay(200);                       // brief flash
    digitalWrite(calibration_LED, LOW);
    delay(3000);

    //blue
    curr = averageColor();
    blueR = curr.R;
    blueG = curr.G;
    blueB = curr.G;

    digitalWrite(calibration_LED, HIGH);
    delay(200);                       // brief flash
    digitalWrite(calibration_LED, LOW);
    delay(3000);

    //black
    curr = averageColor();
    blackR = curr.R;
    blackG = curr.G;
    blackB = curr.G;

    digitalWrite(calibration_LED, HIGH);
    delay(200);                       // brief flash
    digitalWrite(calibration_LED, LOW);
    delay(3000);

    // //distance
    // int dis = 0;
    // for (int i = 0; i++; i < 20) {
    //     dis += dis_loop();
    // }
    // wall_lim = dis/20;

    // digitalWrite(calibration_LED, HIGH);
    // delay(200);                       // brief flash
    // digitalWrite(calibration_LED, LOW);
    // delay(1500);

}


RGBvals averageColor() {
    
    int r,g,b = 0;
    RGBvals curr = colorRead();
    r += curr.R;
    g += curr.G;
    b += curr.B;  
    return {r,g,b};
}

RGBvals colorRead() {
    int r,g,b;
    digitalWrite(green_on, LOW);
    digitalWrite(red_on, LOW);
    digitalWrite(blue_on, LOW);

    // green
    digitalWrite(green_on, HIGH);
    g = read_avg(color_intensity_in);
    digitalWrite(green_on, LOW);

    // red
    digitalWrite(red_on, HIGH);
    r = read_avg(color_intensity_in);
    digitalWrite(red_on, LOW);

    // // blue
    digitalWrite(blue_on, HIGH);
    b = read_avg(color_intensity_in);
    digitalWrite(blue_on, LOW);
    return {r,g,b};
}