# Baofeng Pocket Programmer

Standalone Arduino-based SD-card backup/restore tool for compatible Baofeng radios. The initial target is a Keyestudio MAX / Arduino Mega 2560-compatible board.

## Current status

This is an initial modular firmware scaffold. **The UV-10R protocol details in the project brief are not yet verified against the exact radio firmware.** Radio transfer operations are therefore deliberately guarded and must not be enabled until the cable wiring, logic levels, handshake, block ranges, and image format have been validated against a trusted implementation.

## Layout

- `firmware/BaofengPocketProgrammer/BaofengPocketProgrammer.ino` — application entry point
- `firmware/BaofengPocketProgrammer/Config.h` — board pins and feature gates
- `firmware/BaofengPocketProgrammer/Storage.*` — SD card and image file handling
- `firmware/BaofengPocketProgrammer/RadioProtocol.*` — isolated radio transport/protocol boundary
- `firmware/BaofengPocketProgrammer/UserInterface.*` — serial diagnostic menu and UI abstraction
- `.github/workflows/arduino.yml` — Arduino CLI build workflow

## Initial target wiring

For a Mega 2560-compatible board, the default configuration uses:
- SD card CS: pin 53 (change in `Config.h` for your module)
- Radio UART: `Serial1` (Mega TX1 pin 18, RX1 pin 19)
- Common ground between programmer and radio interface
- A correctly wired, radio-compatible interface cable

**Do not connect audio-jack pins based only on an assumed pinout.** Confirm the exact UV-10R variant and cable with reliable documentation and a multimeter. Never apply supply voltage to radio audio/data pins. If using a 5 V MCU, provide suitable level shifting on the MCU-to-radio data line; a divider is not a substitute for verifying the interface's electrical requirements. Do not connect or bridge PTT-related contacts.

## Original graphics engine: PocketGFX

`firmware/BaofengPocketProgrammer/PocketGFX.h` and `.cpp` contain an original, framebuffer-free SPI TFT graphics layer. It does not depend on Adafruit_GFX or another graphics package. It streams drawing operations to the panel so it can work within the small SRAM budget of an ATmega328P-class board.

Implemented primitives: RGB565 colors, pixel, horizontal/vertical line, arbitrary line, outline/fill rectangle, outline/fill circle, rotation, and a compact 3x5 uppercase/digit/punctuation font. It includes preliminary ST7796 and ILI9488 initialization profiles; these are **experimental profiles**, not verified against every 35002 V1.2 hardware revision. ILI9488 SPI panels commonly use 18-bit pixel transfers, while ST7796 is configured here for RGB565.

Example integration (after confirming controller and safe signal levels):

```cpp
#include "PocketGFX.h"
PocketGFX display(/* CS */ 10, /* DC */ 9, /* RESET */ 8);

void setup() {
  display.begin(PocketGFX::PANEL_ST7796, 320, 480); // select only after controller ID is verified
  display.fillScreen(0x0000); // black
  display.fillRect(12, 12, 296, 48, 0x001F); // blue header
  display.drawText(20, 25, "POCKET PROGRAMMER", 0xFFFF, 2, 0x001F);
}
void loop() {}
```

The screen driver and touch driver are intentionally separate. The exact 40-pin connector pinout, fitted LCD controller, touch controller, backlight circuit, and 5 V-to-3.3 V requirements must be verified before wiring or enabling this in the main application. The current application still uses its serial diagnostic menu until that hardware mapping is confirmed. The MAX board variant also needs confirmation: the existing firmware configuration currently targets a Mega 2560-compatible board, which is not interchangeable with an ATmega328P Uno-style MAX.

## Build

Open the sketch folder in Arduino IDE and select **Arduino Mega or Mega 2560** if that matches your Keyestudio MAX board. The GitHub Actions workflow compiles the sketch for `arduino:avr:mega`.

The SD module uses the Arduino SD library. Format the card as FAT16/FAT32 and use simple 8.3 filenames for best compatibility.

## Important limitations

- The protocol implementation is a guarded scaffold, not a claim of verified UV-10R compatibility.
- Restore/write operations are disabled by default.
- Do not write an image from a different radio model or firmware.
- Keep an untouched backup of the radio before attempting any restore.
- Confirm local radio regulations before changing transmit frequencies or other operating parameters.
