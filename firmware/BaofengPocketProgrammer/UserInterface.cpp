#include "UserInterface.h"

void UserInterface::begin(Storage &storage, RadioProtocol &radio) {
  _storage = &storage;
  _radio = &radio;
  showMenu();
}
void UserInterface::showMenu() {
  Serial.println();
  Serial.println(F("=== Baofeng Pocket Programmer ==="));
  Serial.println(F("1 - List SD files"));
  Serial.println(F("2 - Check radio protocol status"));
  Serial.println(F("3 - Backup radio (guarded; currently disabled)"));
  Serial.println(F("4 - Restore image (disabled by default)"));
  Serial.println(F("h - Show menu"));
  Serial.println(F("Touchscreen driver pending exact controller identification."));
}
void UserInterface::poll() {
  if (Serial.available()) handle((char)Serial.read());
}
void UserInterface::handle(char choice) {
  switch (choice) {
    case '1':
      if (_storage) _storage->listFiles(Serial);
      break;
    case '2':
      if (_radio) _radio->identify(Serial);
      break;
    case '3':
      Serial.println(F("No backup started: protocol and memory map must be verified first."));
      break;
    case '4':
      Serial.println(F("Restore is disabled. No radio data was written."));
      break;
    case 'h': case 'H':
      showMenu();
      break;
    case '\r': case '\n': case ' ':
      break;
    default:
      Serial.println(F("Unknown option. Press h for help."));
  }
}
