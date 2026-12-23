#pragma once
#include <Arduino.h>
#include <SPI.h>

// PocketGFX: small, original SPI TFT graphics layer for ATmega328P-class boards.
// No framebuffer and no third-party graphics dependency. All primitives stream
// pixels directly to the panel so RAM use remains bounded.
class PocketGFX {
public:
  enum Panel : uint8_t { PANEL_ST7796, PANEL_ILI9488 };
  PocketGFX(uint8_t csPin, uint8_t dcPin, uint8_t resetPin, uint8_t rotation = 0);
  bool begin(Panel panel, uint16_t width = 320, uint16_t height = 480);
  void setRotation(uint8_t rotation);
  void fillScreen(uint16_t rgb565);
  void drawPixel(int16_t x, int16_t y, uint16_t rgb565);
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
  void drawCircle(int16_t x0, int16_t y0, int16_t radius, uint16_t color);
  void fillCircle(int16_t x0, int16_t y0, int16_t radius, uint16_t color);
  void drawText(int16_t x, int16_t y, const char *text, uint16_t color,
                uint8_t scale = 2, uint16_t background = 0x0000);
  uint16_t width() const { return _width; }
  uint16_t height() const { return _height; }

private:
  uint8_t _cs, _dc, _rst, _rotation;
  uint16_t _width, _height, _nativeWidth, _nativeHeight;
  Panel _panel;
  bool _ready;
  void command(uint8_t value);
  void data(uint8_t value);
  void data16(uint16_t value);
  void setAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
  void pushColor(uint16_t color);
  void pushColorRun(uint16_t color, uint32_t count);
  void writePixelColor(uint16_t color);
  void resetPanel();
  void initST7796();
  void initILI9488();
  bool clipRect(int16_t &x, int16_t &y, int16_t &w, int16_t &h);
};
