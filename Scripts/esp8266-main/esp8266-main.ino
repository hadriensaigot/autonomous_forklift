#include<SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>
#include <AccelStepper.h>
#include <ezButton.h>

#define RAW_SPEED 50
#define RAW_MAX_SPEED 100
#define MICROSTEPS 16

#define VERTICAL_SWITCH_PIN 14 
#define HORIZONTAL_SWITCH_PIN 5
#define DEBOUNCE_TIME 50 // debounce time in milliseconds

#define INSTRUCTIONS_COUNT 13

enum Instruction {
  Stop            = 0,
  Forward         = 1, 
  Backward        = 2,
  TurnRight       = 3,
  TurnLeft        = 4,
  Right           = 5,
  Left            = 6,
  Up              = 7,
  Down            = 8,
  SwitchPressed   = 9,
  SwitchReleased  = 10,
  Pickup          = 11,
  Position        = 200,
};

struct NamedInstruction {
  String name;
  Instruction instruction;
};

NamedInstruction instructions[INSTRUCTIONS_COUNT] = {
  { "stop", Stop },
  { "forward", Forward },
  { "backward", Backward }, 
  { "turnRight", TurnRight },
  { "turnLeft", TurnLeft },
  { "right", Right },
  { "left", Left },
  { "up", Up },
  { "down", Down }, 
  { "switchPressed", SwitchPressed },
  { "switchReleased", SwitchReleased },
  { "pickup", Pickup },
  { "position", Position }
};

// Replace with your network credentials
const char* ssid = "IPhone D";
const char* password = "voldemorz";
const int stepPin = 12;
const int directionPin = 13;

const int speed = RAW_SPEED * MICROSTEPS;
const int maxSpeed = RAW_MAX_SPEED * MICROSTEPS;

ESP8266WebServer server;
AccelStepper verticalStepper = AccelStepper(AccelStepper::DRIVER, stepPin, directionPin);
ezButton verticalSwitch(VERTICAL_SWITCH_PIN);
ezButton horizontalSwitch(HORIZONTAL_SWITCH_PIN);

bool isGoingDown = false;
bool verticalSwitchReleased = true;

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
  verticalSwitch.setDebounceTime(DEBOUNCE_TIME);
  horizontalSwitch.setDebounceTime(DEBOUNCE_TIME);
}

void loop() {

  // Vertical switch
  verticalSwitch.loop();
  if(verticalSwitch.isReleased()) { // for some reason isReleased is called when button is pressed and isPressed when it is released...
    verticalSwitchReleased = false;
    Serial.println("VERT SWICTH PRESSED ");
  }
  if(verticalSwitch.isPressed()) {
      Serial.println("VERT SWICTH RELEASED ");
      verticalSwitchReleased = true;
  }

  // Horizontal switch
  horizontalSwitch.loop();
  if(horizontalSwitch.isReleased()) {
    Serial.println("HORIZ SWICTH PRESSED ");
    sendToArduino(SwitchPressed);
  }
  if(horizontalSwitch.isPressed()) {
      Serial.println("HORIZ SWICTH RELEASED ");
      sendToArduino(SwitchReleased);
  }

  // Server
  server.handleClient();

  // Vertical stepper
  if(!isGoingDown || (isGoingDown && verticalSwitchReleased))
      verticalStepper.runSpeed();
}