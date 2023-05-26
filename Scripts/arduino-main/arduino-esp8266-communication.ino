void handleInstructions() 
{
  int intInstruction = Serial.read();
  if(intInstruction == -1)
    return;
  
  int intPosition = (int)Position;
  // For positions, special handler
  if(intInstruction >= intPosition) {
    if(!enabled)
      enable();
    goToPosition(intInstruction - intPosition);
    return;
  }

  Instruction instruction = (Instruction)intInstruction;
  if(instruction != Stop && !enabled)
    enable();

  switch(instruction) {
    case Stop:
      stop();
      break;
    case Forward:
      setDirection(Forward);
      break;
    case Backward:
      setDirection(Backward);
      break;
    case TurnRight:
      setDirection(TurnRight);
      break;
    case TurnLeft:
      setDirection(TurnLeft);
      break;  
    case Right:
      setDirection(Right);
      break;
    case Left:
      setDirection(Left);
      break;
    case SwitchPressed:
      // TODO
      break;
    case SwitchReleased:
      // TODO
      break;
    default:
      break;
  }
}