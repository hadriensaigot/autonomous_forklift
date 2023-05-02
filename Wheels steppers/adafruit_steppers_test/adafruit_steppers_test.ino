// https://forum.arduino.cc/t/simple-stepper-program/268292
#include <Adafruit_PWMServoDriver.h>
#include "ESP8266WiFi.h"
#include <ESP8266WebServer.h>

#define STEPPERS_COUNT 5
#define STEPS_PER_REVOLUTION 200
#define FRONT_RIGHT_IDX 0
#define FRONT_LEFT_IDX 2
#define BACK_RIGHT_IDX 1
#define BACK_LEFT_IDX 3

ESP8266WebServer server(80);

const char *SSID = "";            // Router's username
const char *PASSWORD = ""; // Router's password

const int directionPins[STEPPERS_COUNT] = {0, 2, 4, 6, 8};
const int stepPins[STEPPERS_COUNT] = {1, 3, 5, 7, 9};

unsigned long curMillis;
unsigned long prevStepMillis[STEPPERS_COUNT] = {0, 0, 0, 0, 0};
const unsigned long millisBetweenSteps = 3; // milliseconds

Adafruit_PWMServoDriver driver = Adafruit_PWMServoDriver();

void setup()
{
  Serial.begin(9600);
  driver.begin();
  driver.setPWMFreq(1600);
  delay(10);
  WiFi.begin(SSID, PASSWORD);

  // while wifi not connected yet, print '.'
  // then after it connected, get out of the loop
  // while (WiFi.status() != WL_CONNECTED)
  // {
  //   delay(500);
  //   Serial.print(".");
  // }
  Serial.println("");
  Serial.println("WiFi connected");
  // Print the IP address
  Serial.println(WiFi.localIP());

  // define server behavior
  server.on("/", handleRoot);
  server.on("/a", goLeft);
  server.on("/d", goRight);
  server.on("/w", goForward);
  server.on("/s", goBackward);
  server.onNotFound(handleNotFound);

  // start server
  server.begin();
  Serial.println("HTTP server started");
}

// =============================================================
//  ====================  SERVER FUNCTIONS  ====================
// =============================================================

void handleNotFound()
{
  server.send(404, "text/plain", "Not found");
}

void handleRoot()
{
  server.send(200, "text/plain", "Hello from ESP8266!");
}

void goForward()
{
  Serial.println("I'm going forward...");
  // move forward for 1 second
  unsigned long timeToStop = curMillis + 1000;
  while (curMillis < timeToStop)
  {
    moveForward();
  }

  server.send(200, "text/plain", "I'm going forward...");
}

void goBackward()
{
  Serial.println("I'm going backward...");
  unsigned long timeToStop = curMillis + 1000;
  while (curMillis < timeToStop)
  {
    moveBackward();
  }
  server.send(200, "text/plain", "I'm going backward...");
}

void goLeft()
{
  Serial.println("I'm going left...");
  unsigned long timeToStop = curMillis + 1000;
  while (curMillis < timeToStop)
  {
    moveSidewaysLeft();
  }
  server.send(200, "text/plain", "I'm going left...");
}

void goRight()
{
  Serial.println("I'm going right...");
  unsigned long timeToStop = curMillis + 1000;
  while (curMillis < timeToStop)
  {
    moveSidewaysRight();
  }
  server.send(200, "text/plain", "I'm going right...");
}


// =============================================================
// ====================  STEPPER FUNCTIONS  ====================
// =============================================================
void moveForward()
{
  setClockwise(FRONT_RIGHT_IDX);
  setClockwise(FRONT_LEFT_IDX);
  setClockwise(BACK_RIGHT_IDX);
  setClockwise(BACK_LEFT_IDX);
  singleStep(FRONT_LEFT_IDX);
  singleStep(FRONT_RIGHT_IDX);
  singleStep(BACK_LEFT_IDX);
  singleStep(BACK_RIGHT_IDX);
}

void moveBackward()
{
  setCounterClockwise(FRONT_RIGHT_IDX);
  setCounterClockwise(FRONT_LEFT_IDX);
  setCounterClockwise(BACK_RIGHT_IDX);
  setCounterClockwise(BACK_LEFT_IDX);
  singleStep(FRONT_LEFT_IDX);
  singleStep(FRONT_RIGHT_IDX);
  singleStep(BACK_LEFT_IDX);
  singleStep(BACK_RIGHT_IDX);
}

void moveSidewaysLeft()
{
  setCounterClockwise(FRONT_LEFT_IDX);
  setClockwise(BACK_LEFT_IDX);
  setClockwise(FRONT_RIGHT_IDX);
  setCounterClockwise(BACK_RIGHT_IDX);
  singleStep(FRONT_LEFT_IDX);
  singleStep(FRONT_RIGHT_IDX);
  singleStep(BACK_LEFT_IDX);
  singleStep(BACK_RIGHT_IDX);
}

void moveSidewaysRight()
{
  setClockwise(FRONT_LEFT_IDX);
  setCounterClockwise(BACK_LEFT_IDX);
  setCounterClockwise(FRONT_RIGHT_IDX);
  setClockwise(BACK_RIGHT_IDX);
  singleStep(FRONT_LEFT_IDX);
  singleStep(FRONT_RIGHT_IDX);
  singleStep(BACK_LEFT_IDX);
  singleStep(BACK_RIGHT_IDX);
}

void setClockwise(int stepperIndex)
{
  driver.setPWM(directionPins[stepperIndex], 4096, 0);
}

void setCounterClockwise(int stepperIndex)
{
  driver.setPWM(directionPins[stepperIndex], 0, 4096);
}

void stepHigh(int stepperIndex)
{
  driver.setPWM(stepPins[stepperIndex], 4096, 0);
}

void stepLow(int stepperIndex)
{
  driver.setPWM(stepPins[stepperIndex], 0, 4096);
}

void singleStep(int stepperIndex)
{
  if (curMillis - prevStepMillis[stepperIndex] >= millisBetweenSteps)
  {
    prevStepMillis[stepperIndex] = curMillis;
    stepHigh(stepperIndex);
    stepLow(stepperIndex);
  }
}

// =============================================================
// ====================  MAIN LOOP  ============================
// =============================================================

void loop()
{
  curMillis = millis();
  // server.handleClient();
  moveForward();

  // // moveForward();
  //  for(int i = 0; i < STEPPERS_COUNT; i++) {
  //     setClockwise(i);
  //     singleStep(i);
  // }
}

