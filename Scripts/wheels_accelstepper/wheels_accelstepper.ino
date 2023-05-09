/*   
 *   Basic example code for controlling a stepper with the AccelStepper library
 *      
 *   by Dejan, https://howtomechatronics.com
 */
#include <AccelStepper.h>

#define RAW_SPEED 150
#define RAW_MAX_SPEED 300
#define MICROSTEPS 16
const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;

#define BACK_RIGHT_IDX 0
#define BACK_LEFT_IDX 1
#define FRONT_RIGHT_IDX 2
#define FRONT_LEFT_IDX 3
const int stepPins[4] = {2, 3, 4, 12};
const int directionPins[4] = {5, 6, 7, 13};
AccelStepper wheels[4] = {
  AccelStepper(AccelStepper::DRIVER, stepPins[BACK_RIGHT_IDX], directionPins[BACK_RIGHT_IDX]), // Back Right Wheel
  AccelStepper(AccelStepper::DRIVER, stepPins[BACK_LEFT_IDX], directionPins[BACK_LEFT_IDX]), // Back Left Wheel
  AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_RIGHT_IDX], directionPins[FRONT_RIGHT_IDX]), // Front Right Wheel
  AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_LEFT_IDX], directionPins[FRONT_LEFT_IDX]) // Front Left Wheel
};

void setup() {
  for(int i = 0; i < 4; i++) {
    wheels[i].setMaxSpeed(maxSpeed);
  }
  goLeft();
}

void loop() {
  for(int i = 0; i < 4; i++) {
    wheels[i].runSpeed();
  }
}

void goForward()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void goBackward()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void goLeft()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void goRight()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void turnAround()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void diagonalFrontLeft()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

