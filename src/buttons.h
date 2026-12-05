// Debounced push button / switch with short and long press detection.
// Hardware-independent: feed it the raw "pressed" level and a millisecond time.

#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdbool.h>
#include <stdint.h>

#define BUTTON_DEBOUNCE_MS 20
#define BUTTON_LONG_MS 1000

// Event bits returned by button_update.
#define BUTTON_PRESS 0x1    // became pressed
#define BUTTON_RELEASE 0x2  // became released
#define BUTTON_SHORT 0x4    // released before BUTTON_LONG_MS
#define BUTTON_LONG 0x8     // held for BUTTON_LONG_MS (fires once, while held)

typedef struct {
    bool raw;
    bool pressed;  // debounced state
    bool long_fired;
    uint32_t raw_since_ms;
    uint32_t pressed_ms;
} button_t;

// A button already held at init produces no events until released.
void button_init(button_t *b, bool pressed, uint32_t now_ms);
unsigned button_update(button_t *b, bool raw_pressed, uint32_t now_ms);

#endif
