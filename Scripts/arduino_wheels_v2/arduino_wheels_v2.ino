#include <AccelStepper.h>

int data; //Initialized variable to store recieved data

const int stepPin = 2;
const int directionPin = 5;
AccelStepper wheel = AccelStepper(AccelStepper::DRIVER, stepPin, directionPin);

bool read = true;

void setup() {
  //Serial Begin at 9600 Baud 
  Serial.begin(9600);

  wheel.setMaxSpeed(1000);
  wheel.setSpeed(1000);
}

void loop() {
  if(read) {
    data = Serial.read(); //Read the serial data and store it
  }
  if(data == 123) {
    read = false;
    wheel.runSpeed();
  }
}