#include<SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>

enum Direction {
  Front,
  Back,
  Left,
  Right,
  Stop
};

// Replace with your network credentials
const char* ssid = "IPhone D";
const char* password = "voldemorz";

ESP8266WebServer server;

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
}

void loop() {
  server.handleClient();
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
  else if (stop) 
  {
    sendDirectionToArduino(Stop);
  }

  Serial.printf("Forward %d \n", forward);
  Serial.printf("Backward %d \n", backward);
  Serial.printf("Left %d \n", left);
  Serial.printf("Right %d \n", right);
  Serial.printf("Stop %d \n", stop);

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "Hello man");
}

void sendDirectionToArduino(Direction dir) {
  Serial.printf("Writing %d", (int)dir);
  s.write((int)dir);
}