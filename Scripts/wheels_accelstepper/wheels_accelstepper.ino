/*
 *   Basic example code for controlling a stepper with the AccelStepper library
 *
 *   by Dejan, https://howtomechatronics.com
 */
#include <AccelStepper.h>
#include <WiFi.h>
#include <SPI.h>

#define RAW_SPEED 150 / 2
#define RAW_MAX_SPEED 300 / 2
#define MICROSTEPS 16
const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;

#define BACK_RIGHT_IDX 0
#define BACK_LEFT_IDX 1
#define FRONT_RIGHT_IDX 2
#define FRONT_LEFT_IDX 3

#define ONE_UNIT_LENGTH 7500
#define NINETY_DEGREE_STEP 3500

const int stepPins[4] = {2, 3, 4, 12};
const int directionPins[4] = {5, 6, 7, 13};
AccelStepper wheels[4] = {
    AccelStepper(AccelStepper::DRIVER, stepPins[BACK_RIGHT_IDX], directionPins[BACK_RIGHT_IDX]),   // Back Right Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[BACK_LEFT_IDX], directionPins[BACK_LEFT_IDX]),     // Back Left Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_RIGHT_IDX], directionPins[FRONT_RIGHT_IDX]), // Front Right Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_LEFT_IDX], directionPins[FRONT_LEFT_IDX])    // Front Left Wheel
};

void setup()
{
  for (int i = 0; i < 4; i++)
  {
    wheels[i].setMaxSpeed(maxSpeed);
  }
  delay(3000);
  moveToPosition1AndReturn();
  moveToPosition2AndReturn();
}

void loop()
{
}

void moveToPosition1AndReturn()
{
  goForward(ONE_UNIT_LENGTH * 0.3);
  delay(1000);
  turnCounterClockwise(NINETY_DEGREE_STEP);
  delay(1000);
  goForward(ONE_UNIT_LENGTH * 0.6);
  delay(1000);
  goBackward(ONE_UNIT_LENGTH * 0.6);
  delay(1000);
  turnClockwise(NINETY_DEGREE_STEP);
  delay(1000);
  goBackward(ONE_UNIT_LENGTH * 0.3);
  delay(3000);
}

void moveToPosition2AndReturn()
{
  goForward(ONE_UNIT_LENGTH);
  delay(1000);
  turnCounterClockwise(NINETY_DEGREE_STEP);
  delay(1000);
  goForward(ONE_UNIT_LENGTH * 0.6);
  delay(1000);
  goBackward(ONE_UNIT_LENGTH * 0.6);
  delay(1000);
  turnClockwise(NINETY_DEGREE_STEP);
  delay(1000);
  goBackward(ONE_UNIT_LENGTH);
  delay(3000);
}

void move(int step)
{
  unsigned long endTime = millis() + step;
  while (millis() < endTime)
  {
    for (int i = 0; i < 4; i++)
    {
      wheels[i].runSpeed();
    }
  }
}

void goForward(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
  move(step);
}

void goBackward(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
  move(step);
}

void goLeft(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
  move(step);
}

void goRight(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
  move(step);
}

void turnClockwise(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
  move(step);
}

void turnCounterClockwise(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
  move(step);
}

void diagonalFrontLeft()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void stop()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(0);
  wheels[FRONT_LEFT_IDX].setSpeed(0);
  wheels[BACK_RIGHT_IDX].setSpeed(0);
  wheels[BACK_LEFT_IDX].setSpeed(0);
}