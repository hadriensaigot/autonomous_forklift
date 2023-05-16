#include <AccelStepper.h>
#include <SoftwareSerial.h>

#define RAW_SPEED 75
#define RAW_MAX_SPEED 300
#define MICROSTEPS 16

#define BACK_RIGHT_IDX 0
#define BACK_LEFT_IDX 1
#define FRONT_RIGHT_IDX 2
#define FRONT_LEFT_IDX 3

#define ONE_UNIT_LENGTH 3300
#define NINETY_DEGREE_STEP_CLK 3625
#define NINETY_DEGREE_STEP_CNTCLK 3580

enum Direction
{
  Front,
  Back,
  Left,
  Right,
  Clockwise,
  CounterClockwise,
  Stop
};

enum Row
{
  Row1,
  Row2,
  Row3
};

enum Position
{
  Position1,
  Position2,
  Position3,
  Position4,
  Position5,
  Position6,
  Position7,
  Position8
};

const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;
const int enablePin = 8;
const int stepPins[4] = {2, 3, 4, 12};
const int directionPins[4] = {5, 6, 7, 13};

bool enabled;
unsigned long length = 0;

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
  handleInput();
}

void handleInput()
{
  int intPosition = Serial.read();
  if (intPosition == -1)
    return;

  Position position = (Position)intPosition;
  if (!enabled)
    enable();

  goToPosition(position);
}

void goToPosition(Position position)
{
  switch (position)
  {
  case Position1:
    moveToSidePositionAndReturn(deliverLeft, Row1);
    break;
  case Position2:
    moveToSidePositionAndReturn(deliverRight, Row1);
    break;
  case Position3:
    moveToSidePositionAndReturn(deliverLeft, Row2);
    break;
  case Position4:
    moveToSidePositionAndReturn(deliverRight, Row2);
    break;
  case Position5:
    moveToSidePositionAndReturn(deliverLeft, Row3);
    break;
  case Position6:
    moveToSidePositionAndReturn(deliverRight, Row3);
    break;
  case Position7:
    moveToForwardPosition1AndReturn();
    break;
  case Position8:
    moveToForwardPosition2AndReturn();
    break;
  default:
    break;
  }
}

void moveToSidePositionAndReturn(void (*deliver)(), Row row)
{
  setRow(row);
  setDirection(Front);
  move(length);
  delay(1000);
  deliver();
  setDirection(Back);
  move(length);
  delay(3000);
}

void moveToForwardPosition1AndReturn()
{
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(1500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(500);
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
}

void moveToForwardPosition2AndReturn()
{
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 2);
  delay(1500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 2);
  delay(500);
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
}

void deliverLeft()
{
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
}

void deliverRight()
{
  setDirection(Clockwise);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
  setDirection(Front);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(Back);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(CounterClockwise);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
}

void move(unsigned long step)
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

void setDirection(Direction direction)
{
  switch (direction)
  {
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
  case Clockwise:
    turnClockwise();
    break;
  case CounterClockwise:
    turnCounterClockwise();
    break;
  case Stop:
  default:
    stop();
  }
}

void setRow(Row row)
{
  switch (row)
  {
  case Row1:
    length = ONE_UNIT_LENGTH;
    break;
  case Row2:
    length = ONE_UNIT_LENGTH * 1.8;
    break;
  case Row3:
    length = ONE_UNIT_LENGTH * 2.5;
    break;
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

void turnClockwise()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void turnCounterClockwise()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void diagonalFrontLeft()
{
  wheels[FRONT_RIGHT_IDX].setSpeed(0);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(0);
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