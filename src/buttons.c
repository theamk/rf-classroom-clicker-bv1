#include "buttons.h"

void button_init(button_t *b, bool pressed, uint32_t now_ms) {
    b->raw = pressed;
    b->pressed = pressed;
    b->long_fired = pressed;  // suppress SHORT/LONG for a button held at boot
    b->raw_since_ms = now_ms;
    b->pressed_ms = now_ms;
}

unsigned button_update(button_t *b, bool raw_pressed, uint32_t now_ms) {
    unsigned events = 0;
    if (raw_pressed != b->raw) {
        b->raw = raw_pressed;
        b->raw_since_ms = now_ms;
    }
    if (b->raw != b->pressed && now_ms - b->raw_since_ms >= BUTTON_DEBOUNCE_MS) {
        b->pressed = b->raw;
        if (b->pressed) {
            events |= BUTTON_PRESS;
            b->pressed_ms = now_ms;
            b->long_fired = false;
        } else {
            events |= BUTTON_RELEASE;
            if (!b->long_fired) {
                events |= BUTTON_SHORT;
            }
        }
    }
    if (b->pressed && !b->long_fired && now_ms - b->pressed_ms >= BUTTON_LONG_MS) {
        b->long_fired = true;
        events |= BUTTON_LONG;
    }
    return events;
}
