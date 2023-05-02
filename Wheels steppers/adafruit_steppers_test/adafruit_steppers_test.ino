// https://forum.arduino.cc/t/simple-stepper-program/268292
#include <Adafruit_PWMServoDriver.h>

#define STEPPERS_COUNT 5
#define STEPS_PER_REVOLUTION 200

const int directionPins[STEPPERS_COUNT] = {0, 2, 4, 6, 8};
const int stepPins[STEPPERS_COUNT] = {1, 3, 5, 7, 9};

unsigned long curMillis;
unsigned long prevStepMillis[STEPPERS_COUNT] = {0, 0, 0, 0, 0};
const unsigned long millisBetweenSteps = 3; // milliseconds

Adafruit_PWMServoDriver driver = Adafruit_PWMServoDriver();

void setup()
{
  Serial.begin(9600);
  driver.begin();
  driver.setPWMFreq(1600);
  delay(10);
}

void loop()
{
  curMillis = millis();

	// Set motor direction clockwise
  for(int i = 0; i < STEPPERS_COUNT; i++) {
      setClockwise(i);
      singleStep(i);
  }
}

void setClockwise(int stepperIndex) {
  	driver.setPWM(directionPins[stepperIndex], 4096, 0);
}

void setCounterClockwise(int stepperIndex) {
  	driver.setPWM(directionPins[stepperIndex], 0, 4096);
}

void stepHigh(int stepperIndex) {
    driver.setPWM(stepPins[stepperIndex], 4096, 0);
}

void stepLow(int stepperIndex) {
    driver.setPWM(stepPins[stepperIndex], 0, 4096);
}

void singleStep(int stepperIndex) {
    if (curMillis - prevStepMillis[stepperIndex] >= millisBetweenSteps) {
        prevStepMillis[stepperIndex] = curMillis;
        stepHigh(stepperIndex);
        stepLow(stepperIndex);
    }
}