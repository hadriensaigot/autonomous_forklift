#define PICKUP_FORWARD_TIMEOUT 3000
#define PICKUP_UP_TIME 1000

void pickupDown() {
  setVerticalDirection(Down);
  pickupState = PickUpDown;
}

void pickupForward() {
  pickupState = PickUpForward;
  sendToArduino(Forward);
  pickupForwardTimeout = millis() + PICKUP_FORWARD_TIMEOUT;
}

void pickupUp() {
  sendToArduino(Stop);
  pickupState = PickUpUp;
  setVerticalDirection(Up);
  pickupUpStop = millis() + PICKUP_UP_TIME;
}

