void setDirection(Instruction direction) 
{
  switch(direction) {
    case Forward:
      forward();
      break;
    case Backward:
      backward();
      break;
    case Left:
      left();
      break;
    case Right:
      right();
      break;
    case TurnLeft:
      turnCounterClockwise();
      break;
    case TurnRight:
      turnClockwise();
      break;
    case Stop: default:
      stop();
      break;
  }

}

void move()
{
  for (int i = 0; i < 4; i++)
  {
    wheels[i].runSpeed();
  }
}

void forward()
{
  wheels[0].setSpeed(speed);
  return;

  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(-speed);
  wheels[BACK_RIGHT_IDX].setSpeed(-speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void backward()
{
  wheels[1].setSpeed(speed);
  return;

  wheels[FRONT_RIGHT_IDX].setSpeed(speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(speed);
}

void left()
{
  wheels[2].setSpeed(speed);
  return;

  wheels[FRONT_RIGHT_IDX].setSpeed(-speed);
  wheels[FRONT_LEFT_IDX].setSpeed(speed);
  wheels[BACK_RIGHT_IDX].setSpeed(speed);
  wheels[BACK_LEFT_IDX].setSpeed(-speed);
}

void right()
{
  wheels[3].setSpeed(speed);
  return;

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