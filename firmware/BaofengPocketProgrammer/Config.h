#pragma once
#include <Arduino.h>

// Defaults target an Arduino Mega 2560-compatible Keyestudio MAX.
// Confirm the exact board and change these pins before wiring.
static const uint8_t SD_CS_PIN = 53;
#define RADIO_PORT Serial1
static const uint32_t RADIO_BAUD = 9600;
static const uint16_t RADIO_BLOCK_SIZE = 64;

// The address ranges below came from an unverified project brief.
// Validate against the exact UV-10R firmware before enabling transfers.
static const uint16_t MAIN_START = 0x0000;
static const uint16_t MAIN_END   = 0x1800;
static const uint16_t AUX_START  = 0x1EC0;
static const uint16_t AUX_END    = 0x2000;

// Safety gate: restore/write is unavailable unless explicitly enabled.
// Do not enable until protocol, image format, and radio variant are verified.
#define ENABLE_EXPERIMENTAL_RADIO_WRITES 0
#define ENABLE_EXPERIMENTAL_RADIO_READS  0

static const unsigned long RADIO_TIMEOUT_MS = 1500;
