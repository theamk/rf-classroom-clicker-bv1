// Battery and power switch state, from the voltage after the POWER switch.
// Hardware-independent: feed it one reading (in mV, battery side of the
// divider) per millisecond or so.
//
// The POWER switch sits between the battery and everything else, and a 1:1
// divider after it goes to an ADC pin. With the switch off the reading is
// ~0 V; if the Pico still runs (from USB), the station pretends to be off.
// With the switch on, the reading is the battery voltage.

#ifndef BATTERY_LOGIC_H
#define BATTERY_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

// Switch detection, with hysteresis: a protected cell never reads below its
// ~2.4 V protection cutoff while connected.
#define BATTERY_OFF_BELOW_MV 1500
#define BATTERY_ON_ABOVE_MV 2000
#define BATTERY_DEBOUNCE_SAMPLES 20

// Warnings, when not on USB. The protection board's cutoff is much lower
// (~2.4 V) and wears the cell, so the user should switch off before that.
#define BATTERY_LOW_MV 3450
#define BATTERY_CRITICAL_MV 3300

typedef struct {
    bool on;            // POWER switch on
    int pending;        // consecutive samples disagreeing with `on`
    uint32_t filtered;  // smoothed battery voltage, mV * 64
} battery_t;

typedef struct {
    bool on;
    uint32_t mv;     // smoothed
    int percent;     // 0-100, rough
    bool usb;        // USB power present (battery is charging)
    bool low;        // below BATTERY_LOW_MV and not on USB
    bool critical;   // below BATTERY_CRITICAL_MV and not on USB
} battery_info_t;

// Starts from the first reading, without debouncing.
void battery_init(battery_t *b, uint32_t mv);

// Returns true if the switch state changed.
bool battery_update(battery_t *b, uint32_t mv);

void battery_info(const battery_t *b, bool usb, battery_info_t *out);

// Rough state of charge of a Li-ion cell at rest, from its voltage.
int battery_percent(uint32_t mv);

#endif
