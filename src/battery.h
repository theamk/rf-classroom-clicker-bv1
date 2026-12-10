// Battery voltage (after the POWER switch, via a 1:1 divider on
// PIN_BATTERY_SENSE) and USB power presence (the Pico's VBUS sense pin).
//
// Build with -D BATTERY_SENSE=0 if the divider is not wired: the station is
// then always on and shows no battery indicator.

#ifndef BATTERY_H
#define BATTERY_H

#include <stdbool.h>
#include <stdint.h>

#ifndef BATTERY_SENSE
#define BATTERY_SENSE 1
#endif

void battery_hw_init(void);

// Battery-side voltage in mV.
uint32_t battery_hw_read_mv(void);

bool battery_hw_usb_present(void);

#endif
