// Teacher station pin assignment; keep in sync with hw/README.md.

#ifndef PINS_H
#define PINS_H

#define PIN_RADIO_RX 1

#define PIN_BTN_MASK_ANSWERS 2
#define PIN_BTN_CLEAR_ALL 3
#define PIN_BTN_CLEAR_FIRST 4
#define PIN_BTN_SETUP 5
#define PIN_BTN_BLINK_LEDS 6

// Battery voltage after the POWER switch, via a 1:1 divider (ADC0).
// USB power presence is read from PICO_VBUS_PIN (GP24, on the Pico board).
#define PIN_BATTERY_SENSE 26

#define PIN_LEDS_STUDENT 14
#define PIN_LEDS_TEACHER 15

// TFT on SPI0
#define PIN_TFT_CS 17
#define PIN_TFT_SCK 18
#define PIN_TFT_MOSI 19
#define PIN_TFT_DC 20
#define PIN_TFT_RESET 21
#define PIN_TFT_LED 22

#endif
