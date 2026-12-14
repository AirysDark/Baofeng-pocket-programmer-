#pragma once
#include <Arduino.h>
#include "Storage.h"
#include "RadioProtocol.h"

class UserInterface {
public:
  void begin(Storage &storage, RadioProtocol &radio);
  void poll();
private:
  Storage *_storage = nullptr;
  RadioProtocol *_radio = nullptr;
  void showMenu();
  void handle(char choice);
};
