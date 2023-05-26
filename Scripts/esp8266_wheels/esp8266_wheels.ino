#include<SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>
#include <AccelStepper.h>
#include <ezButton.h>

#define RAW_SPEED 50
#define RAW_MAX_SPEED 100
#define MICROSTEPS 16
#define END_SWITCH_PIN 14 
#define DEBOUNCE_TIME 50 // debounce time in milliseconds

enum Direction {
  Front,
  Back,
  Left,
  Right,
  Up,
  Down,
  Stop
};

// Replace with your network credentials
const char* ssid = "Lolo";
const char* password = "jesuispauvre";
const int stepPin = 12;
const int directionPin = 13;

const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;

ESP8266WebServer server;
AccelStepper verticalStepper = AccelStepper(AccelStepper::DRIVER, stepPin, directionPin);
ezButton limitSwitch(END_SWITCH_PIN);  // create ezButton object that attaches to pin
Direction direction = Stop;
bool released = true;

//Started SoftwareSerial at RX and GPIO02 pin of ESP8266/NodeMCU
SoftwareSerial s(4,2);

void setup() {
  // Serial port for debugging purposes
  Serial.begin(115200);
  // Serial port to communicate with the Arduino
  s.begin(9600);

  // Connect to Wifi
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi..");
    delay(1000);
  }

  Serial.println("\nConnected.");
  Serial.print("IP Adress: ");
  Serial.println(WiFi.localIP());

  // Handle POST requests on /commands
  server.on("/commands", HTTP_POST, handleCommands);

  server.begin();

  verticalStepper.setMaxSpeed(maxSpeed);
  limitSwitch.setDebounceTime(DEBOUNCE_TIME);
}

void loop() {
  limitSwitch.loop(); // MUST call the loop() function first for the limit switch
  if(limitSwitch.isReleased()) { // for some reason isReleased is called when button is pressed and isPressed when it is released...
    Serial.println("Limit switch pressed, stop");
    released = false;
  }

  if(limitSwitch.isPressed()) { // for some reason isReleased is called when button is pressed and isPressed when it is released...
    Serial.println("Limit switch release, stop");
    released = true;
  }

  server.handleClient();

  if(direction != Down || (direction == Down && released)) {
      verticalStepper.runSpeed();
  }
}

void handleCommands() {
  String json = server.arg("plain");
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, json);
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }

  bool forward = doc["forward"].as<bool>();
  bool backward = doc["backward"].as<bool>();
  bool left = doc["left"].as<bool>();
  bool right = doc["right"].as<bool>();
  bool up = doc["up"].as<bool>();
  bool down = doc["down"].as<bool>();
  bool stop = doc["stop"].as<bool>();

  if(forward) 
  {
    sendDirectionToArduino(Front);
  } 
  else if (backward) 
  {
    sendDirectionToArduino(Back);
  }
  else if (left)
  {
    sendDirectionToArduino(Left);
  }
  else if (right)
  {
    sendDirectionToArduino(Right);
  }
  else if (up)
  {
    setVerticalDirection(Up);
  }
  else if (down)
  {
    setVerticalDirection(Down);
  }
  else if (stop) 
  {
    sendDirectionToArduino(Stop);
    setVerticalDirection(Stop);
  }

  Serial.printf("Received %d, %d, %d, %d, %d, %d, %d \n", forward, backward, left, right, up, down, stop);

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "Hello man");
}

void sendDirectionToArduino(Direction dir) 
{
  Serial.printf("Writing %d", (int)dir);
  if(dir != Stop)
    setVerticalDirection(Stop);
  s.write((int)dir);
  direction = dir;
}

void setVerticalDirection(Direction dir) 
{
  int actual_speed = 0;
  switch(dir) 
  {
    case Up:
      Serial.printf("Going up");
      sendDirectionToArduino(Stop);
      actual_speed = -speed;
      break;
    case Down:
      Serial.printf("Going down");
      sendDirectionToArduino(Stop);
      actual_speed = speed;
      break;
    default:
      break;
  }
  verticalStepper.setSpeed(actual_speed);
  direction = dir;
}