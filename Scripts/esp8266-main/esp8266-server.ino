void handleCommands() {
  String plain = server.arg("plain");
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, plain);
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }

  for(int i = 0; i < INSTRUCTIONS_COUNT; i++) {
    NamedInstruction namedInstr = instructions[i];

    JsonVariant jsonVar = doc[namedInstr.name];
    if(!jsonVar.isNull()) {
      dispatchInstruction(namedInstr.instruction, jsonVar.as<String>());
    }
  }

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "Hello man");
}