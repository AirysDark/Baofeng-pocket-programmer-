#include "Storage.h"

bool Storage::begin(uint8_t chipSelect) {
  _ready = SD.begin(chipSelect);
  return _ready;
}
bool Storage::ready() const { return _ready; }

bool Storage::isSafeFilename(const char *name) const {
  if (!name || !*name) return false;
  // Keep names simple and avoid path traversal or nested paths.
  for (const char *p = name; *p; ++p) {
    const char c = *p;
    if (!(isalnum(c) || c == '_' || c == '-' || c == '.')) return false;
  }
  return strchr(name, '/') == nullptr && strchr(name, '\\') == nullptr;
}

void Storage::listFiles(Stream &out) {
  if (!_ready) { out.println(F("SD card not ready.")); return; }
  File root = SD.open("/");
  if (!root) { out.println(F("Could not open SD root.")); return; }
  out.println(F("Files on SD:"));
  File entry = root.openNextFile();
  while (entry) {
    if (!entry.isDirectory()) {
      out.print(F("  "));
      out.print(entry.name());
      out.print(F("  "));
      out.print(entry.size());
      out.println(F(" bytes"));
    }
    entry.close();
    entry = root.openNextFile();
  }
  root.close();
}

bool Storage::createBackupFile(const char *name, File &file) {
  if (!_ready || !isSafeFilename(name)) return false;
  file = SD.open(name, FILE_WRITE);
  return (bool)file;
}
bool Storage::openImage(const char *name, File &file) {
  if (!_ready || !isSafeFilename(name)) return false;
  file = SD.open(name, FILE_READ);
  return (bool)file;
}
