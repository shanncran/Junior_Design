#include <Arduino.h>

// define variables for motor 1 (left)
const int fmotor_L = 8;
const int bmotor_L = 7;

// define variables for motor 2 (right)
const int fmotor_R = 13;
const int bmotor_R = 12;

// define PWM pin for H-Bridge enables
const int enable_L = 6;
const int enable_R = 11;

int motorspeed_L = 150;
int motorspeed_R = 100;

int speed_ratio = 1;

//color 
int intensity_in = A5;
int yellow_on = 2;
int red_on = 3;
int blue_on = 4;
int numSamples = 20;

//function declarations
void turn(int speedL, int speedR);
void drive(int speed);
void colorLoop();
int read_avg();

void setup(){
  Serial.begin(9600);
  pinMode(fmotor_L, OUTPUT);
  pinMode(bmotor_L, OUTPUT);
  pinMode(fmotor_R, OUTPUT);
  pinMode(bmotor_R, OUTPUT);
  pinMode(enable_L, OUTPUT);
  pinMode(enable_R, OUTPUT);

  // digitalWrite(fmotor_L, HIGH);
  // digitalWrite(fmotor_R, HIGH);

  Serial.println("test\n");

  //** COLOR SENSING **
  // Serial.begin(9600);
  // Serial.println("Serial Monitor Ready!");
  // pinMode(yellow_on, OUTPUT);
  // pinMode(red_on, OUTPUT);
  // pinMode(blue_on, OUTPUT);
  // // analogReference(INTERNAL);
  // delay(2000);
}


void loop(){
  digitalWrite(bmotor_L, LOW);
  digitalWrite(bmotor_R, LOW);
  digitalWrite(fmotor_L, HIGH);
  digitalWrite(fmotor_R, HIGH);
  Serial.println("here\n");
  drive(250);
  delay(3000);
  Serial.println("turn\n");
  turn(100, 300);
  delay(3000);
  drive(0);
  delay(3000);
  digitalWrite(fmotor_L, LOW);
  digitalWrite(fmotor_R, LOW);
  digitalWrite(bmotor_L, HIGH);
  digitalWrite(bmotor_R, HIGH);
  drive(250);
  delay(3000);
  //colorLoop();
}

void drive(int speed) {
  int speedL, speedR; //converts speed to speed1 & speed2 with ratio
  speedL = speed * speed_ratio;
  analogWrite(enable_L, speedL);
  analogWrite(enable_R, speed);
}

void turn(int speedL, int speedR){
  analogWrite(enable_L, speedL);
  analogWrite(enable_R, speedR);
}

void colorLoop() {
  digitalWrite(yellow_on, LOW);
  digitalWrite(red_on, LOW);
  digitalWrite(blue_on, LOW);
  delay(200);
  int ambient = read_avg();

  // yellow
  digitalWrite(yellow_on, HIGH);
  delay(200);
  int y = read_avg();
  digitalWrite(yellow_on, LOW);

  // red
  digitalWrite(red_on, HIGH);
  delay(200);
  int r = read_avg();
  digitalWrite(red_on, LOW);

  // // blue
  digitalWrite(blue_on, HIGH);
  delay(200);
  int b = read_avg();
  digitalWrite(blue_on, LOW);

  // normalize
  float sum = r + y + b + 1e-6; // avoid /0
  float rn = (float)r / sum;
  float yn = (float)y / sum;
  float bn = (float)b / sum;

  Serial.print("Raw: R=");
  Serial.println(rn*100);
  Serial.print("Raw: B=");
  Serial.println(bn*100);
  Serial.print("Raw: Y=");
  Serial.println(yn*100);
  Serial.println("\n");
}

int read_avg(){

  long sum = 0;
    for (int i = 0; i < numSamples; i++) {
      sum += analogRead(intensity_in);
      delay(1); // small delay between reads
    }
  return sum / numSamples;
}