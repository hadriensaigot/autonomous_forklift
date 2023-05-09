#include <AccelStepper.h>

#define stepPin 2
#define directionPin 5

#define SPEED 150

AccelStepper axe = (AccelStepper::DRIVER, stepPin, directionPin);

void setup() {
  Serial.begin(9600);
  axe.setMaxSpeed(SPEED);
}

void loop() {
  limitSwitch.loop(); // MUST call the loop() function first for the limit switch

  /* Zone for tests */
  goUp(10);
  delay(100);
  goDown(50);
  /* End of tests */
}

void goUp(long dist){
  long count = dist;
  axe.setSpeed(SPEED);
  if(dist > 0){
    if(axe.runSpeed()){
      count--;}
    }
  }
}

void goDown(long dist){
  long count = dist;
  axe.setSpeed(-SPEED);
  if(dist > 0){
    if(axe.runSpeed()){
      count--;
      }
  }
}
