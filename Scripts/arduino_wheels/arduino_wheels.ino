#include <AccelStepper.h>
#include<SoftwareSerial.h>

#define RAW_SPEED 75
#define RAW_MAX_SPEED 300
#define MICROSTEPS 16

#define BACK_RIGHT_IDX 0
#define BACK_LEFT_IDX 1
#define FRONT_RIGHT_IDX 2
#define FRONT_LEFT_IDX 3

#define ONE_UNIT_LENGTH 7500
#define NINETY_DEGREE_STEP 3500

enum Direction {
  Front,
  Back,
  Left,
  Right,
  Stop
};

const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;
const int enablePin = 8;
const int stepPins[4] = {2, 3, 4, 12};
const int directionPins[4] = {5, 6, 7, 13};

bool enabled;
AccelStepper wheels[4] = {
    AccelStepper(AccelStepper::DRIVER, stepPins[BACK_RIGHT_IDX], directionPins[BACK_RIGHT_IDX]),   // Back Right Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[BACK_LEFT_IDX], directionPins[BACK_LEFT_IDX]),     // Back Left Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_RIGHT_IDX], directionPins[FRONT_RIGHT_IDX]), // Front Right Wheel
    AccelStepper(AccelStepper::DRIVER, stepPins[FRONT_LEFT_IDX], directionPins[FRONT_LEFT_IDX])    // Front Left Wheel
};

void setup()
{
  // Listen to instructions from esp
  Serial.begin(9600);

  pinMode(enablePin, OUTPUT);
  stop();
  for (int i = 0; i < 4; i++)
  {
    wheels[i].setMaxSpeed(maxSpeed);
  }
}

void loop()
{
  tryChangeDirection();
  move();
}

void tryChangeDirection() 
{
  int intDirection = Serial.read();
  if(intDirection == -1)
    return;

  Direction direction = (Direction)intDirection;
  if(direction != Stop && !enabled)
    enable();

  setDirection(direction);
}

void setDirection(Direction direction) 
{
  switch(direction) {
    case Front:
      setForwardDir();
      break;
    case Back:
      setBackwardDir();
      break;
    case Left:
      setLeftDir();
      break;
    case Right:
      setRightDir();
      break;
    case Stop: default:
      stop();
  }

}

void move()
{
  for (int i = 0; i < 4; i++)
  {
    wheels[i].runSpeed();
  }
}

void setForwardDir()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void setBackwardDir()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void setLeftDir()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void setRightDir()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void turnClockwise(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void turnCounterClockwise(int step)
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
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
  enabled = false;
  digitalWrite(enablePin, HIGH); // Disconnect motors
}

void enable()
{
  enabled = true;
  digitalWrite(enablePin, LOW); // Connect motors
}