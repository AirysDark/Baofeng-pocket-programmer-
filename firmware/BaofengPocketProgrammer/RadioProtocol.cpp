#include "RadioProtocol.h"
#include "Config.h"

void RadioProtocol::begin(HardwareSerial &port) {
  _port = &port;
  _port->begin(RADIO_BAUD, SERIAL_8N1);
}

bool RadioProtocol::readByte(uint8_t &value, unsigned long timeoutMs) {
  if (!_port) return false;
  const unsigned long started = millis();
  while (millis() - started < timeoutMs) {
    if (_port->available()) { value = (uint8_t)_port->read(); return true; }
  }
  return false;
}
bool RadioProtocol::writeAll(const uint8_t *data, size_t length) {
  if (!_port || !_port->write(data, length)) return false;
  _port->flush();
  return true;
}

bool RadioProtocol::identify(Stream &log) {
  log.println(F("Protocol handshake is not enabled: UV-10R variant is unverified."));
  log.println(F("Confirm the exact model/firmware and protocol before enabling transfers."));
  return false;
}

bool RadioProtocol::readBlock(uint16_t, uint8_t *, uint8_t) {
  // Deliberately disabled until the supplied protocol notes are verified.
  return false;
}
bool RadioProtocol::writeBlock(uint16_t, const uint8_t *, uint8_t) {
  // Deliberately disabled until the supplied protocol notes are verified.
  return false;
}

bool RadioProtocol::backupTo(File &, Stream &log) {
#if ENABLE_EXPERIMENTAL_RADIO_READS
  log.println(F("Experimental reads enabled. Protocol implementation still requires validation."));
#else
  log.println(F("Radio reads disabled by safety gate in Config.h."));
#endif
  return false;
}

bool RadioProtocol::restoreFrom(File &, Stream &log) {
#if ENABLE_EXPERIMENTAL_RADIO_WRITES
  log.println(F("Write gate enabled, but verified write implementation is not present."));
#else
  log.println(F("Restore/write is disabled in Config.h."));
#endif
  return false;
}
