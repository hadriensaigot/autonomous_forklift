#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>

const char* ssid = "your_SSID";
const char* password = "your_PASSWORD";

AsyncWebServer server(80);

void setupWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void handleGetData(AsyncWebServerRequest *request) {
  File file = SPIFFS.open("/data.csv", "r");
  if (!file) {
    request->send(404, "text/plain", "File not found");
    return;
  }

  String response;
  while (file.available()) {
    response += file.readStringUntil('\n');
    response += "<br>";
  }
  file.close();

  request->send(200, "text/html", response);
}

void setup() {
  Serial.begin(115200);
  setupWiFi();

  if (!SPIFFS.begin()) {
    Serial.println("Failed to mount SPIFFS");
    return;
  }

  server.on("/getdata", HTTP_GET, handleGetData);
  server.begin();
}

void loop() {
  
}