#include <ArduinoJson.h>


StaticJsonBuffer<200> jsonBuffer;

char json[] = "{\"sensor\":\"gps\",\"time\":1351824120,\"data\":[48.756080,2.302038]}"; 

JsonObject& root = jsonBuffer.parseObject(json);

if(!root.success()) {
  Serial.println("parseObject() failed");
  return false;
}

const char* sensor = root["sensor"];
long time = root["time"];
double latitude = root["data"][0];
double longitude = root["data"][1];