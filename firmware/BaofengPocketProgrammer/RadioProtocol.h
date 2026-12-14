#pragma once
#include <Arduino.h>
#include <SD.h>

class RadioProtocol {
public:
  void begin(HardwareSerial &port);
  bool identify(Stream &log);
  bool backupTo(File &out, Stream &log);
  bool restoreFrom(File &in, Stream &log);
private:
  HardwareSerial *_port = nullptr;
  bool readByte(uint8_t &value, unsigned long timeoutMs);
  bool writeAll(const uint8_t *data, size_t length);
  bool readBlock(uint16_t address, uint8_t *data, uint8_t length);
  bool writeBlock(uint16_t address, const uint8_t *data, uint8_t length);
};
