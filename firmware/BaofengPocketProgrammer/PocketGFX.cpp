#include "PocketGFX.h"
#include <string.h>

namespace {
const uint16_t BLACK = 0x0000;
struct Glyph { char c; uint8_t col[3]; };
const Glyph FONT[] PROGMEM = {
 {' ',{0,0,0}}, {'-',{0x04,0x04,0x04}}, {'.',{0,0x10,0}},
 {':',{0,0x0A,0}}, {'/',{0x18,0x06,0x01}}, {'+',{0x04,0x0E,0x04}},
 {'0',{0x0E,0x11,0x0E}}, {'1',{0x00,0x1F,0x00}}, {'2',{0x19,0x15,0x12}},
 {'3',{0x11,0x15,0x0A}}, {'4',{0x07,0x04,0x1F}}, {'5',{0x17,0x15,0x09}},
 {'6',{0x0E,0x15,0x08}}, {'7',{0x01,0x1D,0x03}}, {'8',{0x0A,0x15,0x0A}},
 {'9',{0x02,0x15,0x0E}},
 {'A',{0x1E,0x05,0x1E}}, {'B',{0x1F,0x15,0x0A}}, {'C',{0x0E,0x11,0x11}},
 {'D',{0x1F,0x11,0x0E}}, {'E',{0x1F,0x15,0x11}}, {'F',{0x1F,0x05,0x01}},
 {'G',{0x0E,0x11,0x1D}}, {'H',{0x1F,0x04,0x1F}}, {'I',{0x11,0x1F,0x11}},
 {'J',{0x08,0x10,0x0F}}, {'K',{0x1F,0x04,0x1B}}, {'L',{0x1F,0x10,0x10}},
 {'M',{0x1F,0x02,0x1F}}, {'N',{0x1F,0x06,0x1F}}, {'O',{0x0E,0x11,0x0E}},
 {'P',{0x1F,0x05,0x02}}, {'Q',{0x0E,0x19,0x1E}}, {'R',{0x1F,0x05,0x1A}},
 {'S',{0x12,0x15,0x09}}, {'T',{0x01,0x1F,0x01}}, {'U',{0x0F,0x10,0x0F}},
 {'V',{0x07,0x18,0x07}}, {'W',{0x1F,0x08,0x1F}}, {'X',{0x1B,0x04,0x1B}},
 {'Y',{0x03,0x1C,0x03}}, {'Z',{0x19,0x15,0x13}}
};
uint8_t glyphColumn(char c, uint8_t column) {
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
  for (uint8_t i = 0; i < sizeof(FONT)/sizeof(FONT[0]); ++i) {
    if ((char)pgm_read_byte(&FONT[i].c) == c)
      return pgm_read_byte(&FONT[i].col[column]);
  }
  return 0;
}
}

PocketGFX::PocketGFX(uint8_t csPin, uint8_t dcPin, uint8_t resetPin, uint8_t rotation)
: _cs(csPin), _dc(dcPin), _rst(resetPin), _rotation(rotation & 3),
  _width(320), _height(480), _nativeWidth(320), _nativeHeight(480), _panel(PANEL_ST7796), _ready(false) {}

void PocketGFX::resetPanel() {
  digitalWrite(_cs, HIGH);
  digitalWrite(_rst, HIGH); delay(5);
  digitalWrite(_rst, LOW); delay(20);
  digitalWrite(_rst, HIGH); delay(120);
}
void PocketGFX::command(uint8_t value) {
  SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(_cs, LOW); digitalWrite(_dc, LOW); SPI.transfer(value);
  digitalWrite(_cs, HIGH); SPI.endTransaction();
}
void PocketGFX::data(uint8_t value) {
  SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(_cs, LOW); digitalWrite(_dc, HIGH); SPI.transfer(value);
  digitalWrite(_cs, HIGH); SPI.endTransaction();
}
void PocketGFX::data16(uint16_t value) { data((uint8_t)(value >> 8)); data((uint8_t)value); }

bool PocketGFX::begin(Panel panel, uint16_t width, uint16_t height) {
  _panel = panel; _nativeWidth = width; _nativeHeight = height; _ready = false;
  pinMode(_cs, OUTPUT); pinMode(_dc, OUTPUT); pinMode(_rst, OUTPUT);
  digitalWrite(_cs, HIGH); digitalWrite(_dc, HIGH);
  SPI.begin(); resetPanel();
  if (_panel == PANEL_ST7796) initST7796(); else initILI9488();
  setRotation(_rotation);
  fillScreen(BLACK);
  _ready = true;
  return true;
}
void PocketGFX::initST7796() {
  command(0x11); delay(120);
  command(0xF0); data(0xC3);
  command(0xF0); data(0x96);
  command(0x36); data(0x48);
  command(0x3A); data(0x55); // RGB565
  command(0xB4); data(0x01);
  command(0xB7); data(0xC6);
  command(0xE8); data(0x40); data(0x8A); data(0x00); data(0x00);
  data(0x29); data(0x19); data(0xA5); data(0x33);
  command(0xC1); data(0x06);
  command(0xC2); data(0xA7);
  command(0xC5); data(0x18);
  command(0xE0); data(0xF0); data(0x09); data(0x0B); data(0x06); data(0x04);
  data(0x15); data(0x2F); data(0x54); data(0x42); data(0x3C); data(0x17);
  data(0x14); data(0x18); data(0x1B);
  command(0xE1); data(0xE0); data(0x09); data(0x0B); data(0x06); data(0x04);
  data(0x03); data(0x2B); data(0x43); data(0x42); data(0x3B); data(0x16);
  data(0x14); data(0x17); data(0x1B);
  command(0xF0); data(0x3C);
  command(0xF0); data(0x69);
  command(0x29); delay(20);
}
void PocketGFX::initILI9488() {
  command(0x11); delay(120);
  command(0xE0); data(0x00); data(0x03); data(0x09); data(0x08); data(0x16);
  data(0x0A); data(0x3F); data(0x78); data(0x4C); data(0x09); data(0x0A);
  data(0x08); data(0x16); data(0x1A); data(0x0F);
  command(0xE1); data(0x00); data(0x16); data(0x19); data(0x03); data(0x0F);
  data(0x05); data(0x32); data(0x45); data(0x46); data(0x04); data(0x0E);
  data(0x0D); data(0x35); data(0x37); data(0x0F);
  command(0xC0); data(0x17); data(0x15);
  command(0xC1); data(0x41);
  command(0xC5); data(0x00); data(0x12); data(0x80);
  command(0x36); data(0x48);
  command(0x3A); data(0x66); // ILI9488 SPI commonly uses 18-bit pixels
  command(0xB0); data(0x00);
  command(0xB1); data(0xA0);
  command(0xB4); data(0x02);
  command(0xB6); data(0x02); data(0x02);
  command(0xE9); data(0x00);
  command(0xF7); data(0xA9); data(0x51); data(0x2C); data(0x82);
  command(0x11); delay(120);
  command(0x29); delay(20);
}
void PocketGFX::setRotation(uint8_t rotation) {
  _rotation = rotation & 3;
  _width = (_rotation & 1) ? _nativeHeight : _nativeWidth;
  _height = (_rotation & 1) ? _nativeWidth : _nativeHeight;
  command(0x36);
  const uint8_t madctl[] = {0x48,0x28,0x88,0xE8};
  data(madctl[_rotation]);
}
void PocketGFX::setAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
  command(0x2A); data16(x0); data16(x1);
  command(0x2B); data16(y0); data16(y1);
  command(0x2C);
}
void PocketGFX::writePixelColor(uint16_t color) {
  uint8_t r=(uint8_t)((color>>11)&0x1F), g=(uint8_t)((color>>5)&0x3F), b=(uint8_t)(color&0x1F);
  if (_panel == PANEL_ILI9488) {
    data((uint8_t)((r<<1)|(r>>4))); data((uint8_t)((g<<2)|(g>>4))); data((uint8_t)((b<<1)|(b>>4)));
  } else { data16(color); }
}
void PocketGFX::pushColor(uint16_t color) { writePixelColor(color); }
void PocketGFX::pushColorRun(uint16_t color, uint32_t count) {
  SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(_cs, LOW); digitalWrite(_dc, HIGH);
  uint8_t r=(uint8_t)((color>>11)&0x1F), g=(uint8_t)((color>>5)&0x3F), b=(uint8_t)(color&0x1F);
  uint8_t rr=(uint8_t)((r<<1)|(r>>4)), gg=(uint8_t)((g<<2)|(g>>4)), bb=(uint8_t)((b<<1)|(b>>4));
  while (count--) {
    if (_panel == PANEL_ILI9488) { SPI.transfer(rr); SPI.transfer(gg); SPI.transfer(bb); }
    else { SPI.transfer((uint8_t)(color>>8)); SPI.transfer((uint8_t)color); }
  }
  digitalWrite(_cs, HIGH); SPI.endTransaction();
}
bool PocketGFX::clipRect(int16_t &x, int16_t &y, int16_t &w, int16_t &h) {
  if (w <= 0 || h <= 0 || x >= (int16_t)_width || y >= (int16_t)_height || x+w <= 0 || y+h <= 0) return false;
  if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; }
  if (x+w > _width) w = _width-x; if (y+h > _height) h = _height-y;
  return w > 0 && h > 0;
}
void PocketGFX::fillScreen(uint16_t color) { fillRect(0,0,(int16_t)_width,(int16_t)_height,color); }
void PocketGFX::drawPixel(int16_t x, int16_t y, uint16_t color) {
  if (!_ready || x<0 || y<0 || x>=_width || y>=_height) return;
  setAddressWindow(x,y,x,y); pushColor(color);
}
void PocketGFX::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  if (!clipRect(x,y,w,h)) return;
  setAddressWindow(x,y,x+w-1,y+h-1); pushColorRun(color,(uint32_t)w*(uint32_t)h);
}
void PocketGFX::drawFastHLine(int16_t x,int16_t y,int16_t w,uint16_t c) { fillRect(x,y,w,1,c); }
void PocketGFX::drawFastVLine(int16_t x,int16_t y,int16_t h,uint16_t c) { fillRect(x,y,1,h,c); }
void PocketGFX::drawRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t c) {
  if (w<=0 || h<=0) return; drawFastHLine(x,y,w,c); drawFastHLine(x,y+h-1,w,c);
  drawFastVLine(x,y,h,c); drawFastVLine(x+w-1,y,h,c);
}
void PocketGFX::drawLine(int16_t x0,int16_t y0,int16_t x1,int16_t y1,uint16_t c) {
  int16_t dx=abs(x1-x0), sx=x0<x1?1:-1, dy=-abs(y1-y0), sy=y0<y1?1:-1, err=dx+dy;
  for (;;) { drawPixel(x0,y0,c); if (x0==x1 && y0==y1) break; int16_t e2=2*err;
    if (e2>=dy) { err+=dy; x0+=sx; } if (e2<=dx) { err+=dx; y0+=sy; } }
}
void PocketGFX::drawCircle(int16_t x0,int16_t y0,int16_t r,uint16_t c) {
  if (r<0) return; int16_t x=r,y=0,err=1-r;
  while (x>=y) { drawPixel(x0+x,y0+y,c); drawPixel(x0+y,y0+x,c); drawPixel(x0-y,y0+x,c);
    drawPixel(x0-x,y0+y,c); drawPixel(x0-x,y0-y,c); drawPixel(x0-y,y0-x,c);
    drawPixel(x0+y,y0-x,c); drawPixel(x0+x,y0-y,c); ++y;
    if (err<0) err+=2*y+1; else { --x; err+=2*(y-x)+1; } }
}
void PocketGFX::fillCircle(int16_t x0,int16_t y0,int16_t r,uint16_t c) {
  if (r<0) return; for (int16_t y=-r;y<=r;++y) {
    int32_t remain=(int32_t)r*r-(int32_t)y*y; int16_t x=0;
    while ((int32_t)(x+1)*(x+1)<=remain) ++x; drawFastHLine(x0-x,y0+y,2*x+1,c);
  }
}
void PocketGFX::drawText(int16_t x,int16_t y,const char *text,uint16_t color,uint8_t scale,uint16_t background) {
  if (!text || scale==0) return; int16_t origin=x;
  while (*text) {
    char ch=*text++;
    if (ch=='\n') { x=origin; y+=(int16_t)(7*scale); continue; }
    for (uint8_t col=0;col<4;++col) for (uint8_t row=0;row<5;++row) {
      bool on=(col<3) && ((glyphColumn(ch,col)>>row)&1);
      fillRect(x+col*scale,y+row*scale,scale,scale,on?color:background);
    }
    x+=(int16_t)(5*scale);
  }
}
