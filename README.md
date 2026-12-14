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

## Display support

The exact touchscreen controller and touch interface have not been specified yet. The current firmware provides a compilable serial diagnostic interface and separates UI logic so a display driver can be added once the hardware is identified. No touchscreen pinout is guessed.

## Build

Open the sketch folder in Arduino IDE and select **Arduino Mega or Mega 2560** if that matches your Keyestudio MAX board. The GitHub Actions workflow compiles the sketch for `arduino:avr:mega`.

The SD module uses the Arduino SD library. Format the card as FAT16/FAT32 and use simple 8.3 filenames for best compatibility.

## Important limitations

- The protocol implementation is a guarded scaffold, not a claim of verified UV-10R compatibility.
- Restore/write operations are disabled by default.
- Do not write an image from a different radio model or firmware.
- Keep an untouched backup of the radio before attempting any restore.
- Confirm local radio regulations before changing transmit frequencies or other operating parameters.
