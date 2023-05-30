#define ONE_UNIT_LENGTH 3300
#define NINETY_DEGREE_STEP_CLK 3625
#define NINETY_DEGREE_STEP_CNTCLK 3580

unsigned long length = 0;

void move(unsigned long step)
{
  unsigned long endTime = millis() + step;
  while (millis() < endTime) { }
  sendToArduino(Stop);
}

void goToPosition(int position)
{ 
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
  sendToArduino(Forward);
  move(length);
  delay(1000);
  deliver();
  sendToArduino(Backward);
  move(length);
  delay(3000);
}

void moveToForwardPosition1AndReturn()
{
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(1500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 2.1);
  delay(500);
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
}

void moveToForwardPosition2AndReturn()
{
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 2);
  delay(1500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 2);
  delay(500);
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(500);
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(500);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
}

void deliverLeft()
{
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
}

void deliverRight()
{
  sendToArduino(TurnRight);
  move(NINETY_DEGREE_STEP_CLK);
  delay(1000);
  sendToArduino(Forward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  sendToArduino(Backward);
  move(ONE_UNIT_LENGTH * 0.4);
  delay(1000);
  sendToArduino(TurnLeft);
  move(NINETY_DEGREE_STEP_CNTCLK);
  delay(1000);
}