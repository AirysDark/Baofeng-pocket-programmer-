#include "Config.h"
#include "Storage.h"
#include "RadioProtocol.h"
#include "UserInterface.h"

Storage storage;
RadioProtocol radio;
UserInterface ui;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2500) { }
  Serial.println(F("\nBaofeng Pocket Programmer booting..."));

  if (storage.begin(SD_CS_PIN)) {
    Serial.println(F("SD card initialized."));
  } else {
    Serial.println(F("SD card initialization failed. Check CS pin, wiring, and FAT format."));
  }

  radio.begin(RADIO_PORT);
  Serial.println(F("Radio UART initialized on Serial1; no radio command sent."));
  ui.begin(storage, radio);
}

void loop() {
  ui.poll();
}
