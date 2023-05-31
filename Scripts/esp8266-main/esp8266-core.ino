void dispatchInstruction(Instruction instruction, String arg) {
  int toWrite = (int)instruction;

  switch(instruction) {
    case Stop:
      setVerticalDirection(Stop);
      sendToArduino(Stop);
      break;
    case Up: 
    case Down:
      setVerticalDirection(instruction);
      break;
    case Position:
      goToPosition(arg.toInt());
      break;
    case PickUp:
      pickupDown();
      break;
    default: 
      sendToArduino(toWrite);
      
  }
}