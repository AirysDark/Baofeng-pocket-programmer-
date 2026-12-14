#pragma once
#include <Arduino.h>
#include <SD.h>

class Storage {
public:
  bool begin(uint8_t chipSelect);
  bool ready() const;
  void listFiles(Stream &out);
  bool createBackupFile(const char *name, File &file);
  bool openImage(const char *name, File &file);
  bool isSafeFilename(const char *name) const;
private:
  bool _ready = false;
};
