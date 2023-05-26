#define ONE_UNIT_LENGTH 3300
#define NINETY_DEGREE_STEP_CLK 3625
#define NINETY_DEGREE_STEP_CNTCLK 3580

unsigned long length = 0;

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

void goToPosition(int position)
{
  isGoingToPosition = true;
 
  switch (position)
  {
    case 1:      
      moveToSidePositionAndReturn(deliverLeft, 1);
      break;
    case 2:
      moveToSidePositionAndReturn(deliverRight, 1);
      break;
    case 3:
      moveToSidePositionAndReturn(deliverLeft, 2);
      break;
    case 4:
      moveToSidePositionAndReturn(deliverRight, 2);
      break;
    case 5:
      moveToSidePositionAndReturn(deliverLeft, 3);
      break;
    case 6:
      moveToSidePositionAndReturn(deliverRight, 3);
      break;
    case 7:
      moveToForwardPosition1AndReturn();
      break;
    case 8:
      moveToForwardPosition2AndReturn();
      break;
    default:
      isGoingToPosition = false;
      break;
  }
}

void setRow(int row)
{
  switch (row)
  {
    case 1:
      length = ONE_UNIT_LENGTH;
      break;
    case 2:
      length = ONE_UNIT_LENGTH * 1.8;
      break;
    case 3:
      length = ONE_UNIT_LENGTH * 2.5;
      break;
  }
}

void moveToSidePositionAndReturn(void (*deliver)(), int row)
{
  setRow(row);
  setDirection(Forward);
  move(length);
  delay(1000);
  deliver();
  setDirection(Backward);
  move(length);
  delay(3000);
}

void moveToForwardPosition1AndReturn()
{
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(1500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(500);
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
}

void moveToForwardPosition2AndReturn()
{
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 2);
  delay(1500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 2);
  delay(500);
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
}

void deliverLeft()
{
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
}

void deliverRight()
{
  setDirection(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
  setDirection(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  setDirection(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
}
