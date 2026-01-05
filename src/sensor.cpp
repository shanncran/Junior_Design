#include <Arduino.h>
#include <sensor.h>

int YELLOW_THRESHOLD_SHIFT = 16.5;

// calibration script to determine the threshold values no matetr the surface
int r, g, b;

int redR, redG, redB;
int yellowR, yellowG, yellowB;
int blueR, blueG, blueB;
int blackR, blackG, blackB;
int wall_lim;

// averaging function for multiple analog reads
int read_avg(int intensity_in){
  long sum = 0;
    for (int i = 0; i < numSamples; i++) {
      sum += analogRead(intensity_in);
      delay(2); // small delay between reads
    }
  return sum / numSamples;
}

//initalize both the distance and color sensors
int sensor_init(){
  Serial.begin(9600); // debugging for reading right now
  Serial.println("Serial Monitor Ready!");

  //calibration setup
  pinMode(calibration_button, INPUT_PULLUP);
  pinMode(calibration_LED, OUTPUT);
  
  
  pinMode(infrared, OUTPUT); // turn on inraredled

  // tuen on all the colors
  pinMode(green_on, OUTPUT);
  pinMode(red_on, OUTPUT);
  pinMode(blue_on, OUTPUT);
}

Color color_loop() {
  // Serial.print("r: ");
  // Serial.println(r);
  // Serial.print("g: ");
  // Serial.println(g);
  // Serial.print("b: ");
  // Serial.println(b);
  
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

  return color_sense(r, g, b);
}

//OLD COLOR SENSE
// Color color_sense(int r, int g, int b) {
//   Serial.print("r: ");
//   Serial.println(r);
//   Serial.print("g: ");
//   Serial.println(g);
//   Serial.print("b: ");
//   Serial.println(b);
//     int sum = r + g + b;
//     if (r > 15) {
//         Serial.println("yellow");
//         return YELLOW;
//     } else if (b > 5) {
//         Serial.println("blue");
//         return BLUE;
//     } else if (sum >= 8) { //g needs to be slight higher (ORIGINALY r>2, g<4)
//         Serial.println("red");
//         return RED;
//     } else {
//         Serial.println("black");
//         return BLACK;
//     }
// }

Color color_sense(int r, int g, int b) {
  // Serial.print("r: "); Serial.println(r);
  // Serial.print("g: "); Serial.println(g);
  // Serial.print("b: "); Serial.println(b);

  // squared distance helper (no sqrt needed)
  auto dist2 = [](int r1, int g1, int b1, int r2, int g2, int b2) -> long {
    long dr = r1 - r2;
    long dg = g1 - g2;
    long db = b1 - b2;
    return dr*dr + dg*dg + db*db;
  };

  long dRed    = dist2(r, g, b, redR,    redG,    redB);
  long dYellow = dist2(r, g, b, yellowR, yellowG, yellowB);
  long dBlue   = dist2(r, g, b, blueR,   blueG,   blueB);
  long dBlack  = dist2(r, g, b, blackR,  blackG,  blackB);

  int yellowSum = yellowR + yellowG + yellowB;
  int redSum = redR + redG + redB;

  int currSum = r + g + b;
  if (currSum > (((yellowSum + redSum) /2))-4) {
    return YELLOW;
    Serial.println("Y");
  }

  int yellowThreshold = yellowR - YELLOW_THRESHOLD_SHIFT;
  if (r > yellowThreshold) {
    return YELLOW;
    Serial.println("Y");
  }

  int blue_sum = redB + yellowB;
  if (b > ((redB + yellowB)/2)) {
    return YELLOW;
    Serial.println("Y");
  }

  int blueThreshold = blueB - 4 ;
  if (b > blueThreshold) {
    return BLUE;
  }

  // if (r > 5 || g > 5 || b > 5) {
  //   return RED;
  // }

  long best = dRed;
  Color bestColor = RED;

  if (dYellow < best) { best = dYellow; bestColor = YELLOW; //Serial.println("Yellow"); 
     }
  if (dBlue   < best) { best = dBlue;   bestColor = BLUE; //Serial.println("BLUE");  
    }
  if (dBlack  < best) { best = dBlack;  bestColor = BLACK; //Serial.println("BLACK");  
    }

  // optional debug
  // Serial.print("dRed=");    Serial.println(dRed);
  // Serial.print("dYellow="); Serial.println(dYellow);
  // Serial.print("dBlue=");   Serial.println(dBlue);
  // Serial.print("dBlack=");  Serial.println(dBlack);
  // Serial.print("Chosen color: "); Serial.println(bestColor);

  return bestColor;
}

int dis_loop() {
  
  digitalWrite(infrared, LOW);
  int ambient = read_avg(dist_intensity_in);
  digitalWrite(infrared, HIGH);
  int infrared_read = read_avg(dist_intensity_in);
  Serial.println(infrared_read);
  return infrared_read;

}

void flash_LED() {
    digitalWrite(calibration_LED, HIGH);
    delay(100);
    digitalWrite(calibration_LED, LOW);
    delay(100);
    digitalWrite(calibration_LED, HIGH);
    delay(100);
    digitalWrite(calibration_LED, LOW);
}