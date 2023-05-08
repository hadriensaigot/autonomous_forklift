/*
 * Created by Inés Araujo
 * 
 * Track the position of the fork using an end switch and a stepper to distance conversion
 * 
 * Link to source code of ezButton: https://github.com/ArduinoGetStarted/button/blob/master/src/ezButton.cpp
 * 
 * Parameters to watch:
 * - Debounce time (setup)
 * - Speed
 * 
 */

#include <ezButton.h>
#include <Stepper.h>

#define END_SWITCH_PIN 7
#define DEBOUNCE_TIME 50 // debounce time in milliseconds

#define HOME 0 // Minimum distance from the floor (in mm)
#define TOP 3000 // Maximum distance from the floor (in mm)

#define STEPS_PER_MM 80 // TO_DO: default value, calibrate using motor specifications. Number of steps required to displace the fork 1mm#define AXE_IDX 3
#define stepPin 2
#define directionPin 5

#define SPEED 150

unsigned int x; // height in mm, HOME <= x <= TOP
ezButton limitSwitch(END_SWITCH_PIN);  // create ezButton object that attaches to pin 7;
Stepper stepper(STEPS, 8, 9, 10, 11); // TODO: default initialisation, change default values

void setup() {
  Serial.begin(9600);
  limitSwitch.setDebounceTime(DEBOUNCE_TIME);
  axe.speed(SPEED);
  // Go to HOME
  while(!limitSwitch.isPressed()){goDown(5);}
  x = HOME;
}

void loop() {
  limitSwitch.loop(); // MUST call the loop() function first

  if(limitSwitch.isPressed())
    Serial.println("The limit switch: UNTOUCHED -> TOUCHED");

  if(limitSwitch.isReleased())
    Serial.println("The limit switch: TOUCHED -> UNTOUCHED");

  int state = limitSwitch.getState();
  if(state == HIGH)
    Serial.println("The limit switch: UNTOUCHED");
  else
    Serial.println("The limit switch: TOUCHED");
}

void goUp(){

}

void goDown(int dist){
  // check that limit switch is untouched
  // go down 1mm
  // check again
  //

  axe.setSpeed(-speed);
}

