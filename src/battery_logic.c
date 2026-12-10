#include "battery_logic.h"

// Exponential moving average: each sample moves the value by 1/64.
#define FILTER_SHIFT 6

static bool reads_on(bool currently_on, uint32_t mv) {
    return currently_on ? mv >= BATTERY_OFF_BELOW_MV : mv > BATTERY_ON_ABOVE_MV;
}

void battery_init(battery_t *b, uint32_t mv) {
    b->on = mv > BATTERY_ON_ABOVE_MV;
    b->pending = 0;
    b->filtered = mv << FILTER_SHIFT;
}

bool battery_update(battery_t *b, uint32_t mv) {
    bool changed = false;
    if (reads_on(b->on, mv) != b->on) {
        if (++b->pending >= BATTERY_DEBOUNCE_SAMPLES) {
            b->on = !b->on;
            b->pending = 0;
            b->filtered = mv << FILTER_SHIFT;  // restart smoothing
            changed = true;
        }
    } else {
        b->pending = 0;
    }
    if (!changed) {
        b->filtered += mv - (b->filtered >> FILTER_SHIFT);
    }
    return changed;
}

int battery_percent(uint32_t mv) {
    static const struct {
        uint16_t mv;
        uint8_t percent;
    } curve[] = {
        {3300, 0}, {3500, 5}, {3600, 10}, {3700, 25}, {3750, 40},
        {3800, 55}, {3900, 70}, {4000, 80}, {4100, 90}, {4200, 100},
    };
    const int n = sizeof curve / sizeof curve[0];
    if (mv <= curve[0].mv) {
        return 0;
    }
    for (int i = 1; i < n; i++) {
        if (mv < curve[i].mv) {
            uint32_t span = curve[i].mv - curve[i - 1].mv;
            return curve[i - 1].percent + (curve[i].percent - curve[i - 1].percent) * (mv - curve[i - 1].mv) / span;
        }
    }
    return 100;
}

void battery_info(const battery_t *b, bool usb, battery_info_t *out) {
    out->on = b->on;
    out->mv = b->filtered >> FILTER_SHIFT;
    out->percent = battery_percent(out->mv);
    out->usb = usb;
    out->low = b->on && !usb && out->mv < BATTERY_LOW_MV;
    out->critical = b->on && !usb && out->mv < BATTERY_CRITICAL_MV;
}
