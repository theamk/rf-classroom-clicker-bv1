#include "ev1527.h"

// Accepted range of base period T.
#define T_MIN_US 100
#define T_MAX_US 1000

// Sync is high 1T + low 31T. T is taken from the total length, and the high
// part may be distorted by the receiver to between 0.3T and 2.5T.
#define SYNC_HIGH_MIN_X10 3
#define SYNC_HIGH_MAX_X10 25

// Each bit period (high + low) is nominally 4T; allow +-30%.
// The receiver tends to stretch or shrink high pulses, but the sum is stable,
// so bits are classified by comparing high and low against each other.
#define PERIOD_TOL_PCT 30
// The long part of a bit must be at least this much longer than the short one.
#define BIT_RATIO_MIN_X10 15

void ev1527_init(ev1527_decoder_t *d) {
    d->high_us = 0;
    d->nbits = -1;
    d->bits = 0;
    d->t_us = 0;
    d->period_sum = 0;
}

static bool feed_pair(ev1527_decoder_t *d, uint32_t h, uint32_t l, ev1527_frame_t *out) {
    // Sync: short high followed by a very long low. Checked first so that a
    // sync seen mid-frame restarts decoding.
    uint64_t t = ((uint64_t)h + l) / 32;
    if (t >= T_MIN_US && t <= T_MAX_US) {
        if (h * 10 >= t * SYNC_HIGH_MIN_X10 && h * 10 <= t * SYNC_HIGH_MAX_X10) {
            d->nbits = 0;
            d->bits = 0;
            d->t_us = (uint32_t)t;
            d->period_sum = 0;
            return false;
        }
    }

    if (d->nbits < 0) {
        return false;
    }

    uint64_t p = (uint64_t)h + l;
    uint64_t p_nom = 4 * d->t_us;
    uint64_t shorter = h < l ? h : l;
    uint64_t longer = h < l ? l : h;
    if (p * 100 < p_nom * (100 - PERIOD_TOL_PCT) ||
        p * 100 > p_nom * (100 + PERIOD_TOL_PCT) ||
        longer * 10 < shorter * BIT_RATIO_MIN_X10) {
        d->nbits = -1;
        return false;
    }

    d->bits = (d->bits << 1) | (h > l ? 1u : 0u);
    d->period_sum += (uint32_t)p;
    if (++d->nbits < EV1527_BITS) {
        return false;
    }

    out->code = d->bits;
    out->t_us = d->period_sum / (4 * EV1527_BITS);
    d->nbits = -1;
    return true;
}

bool ev1527_feed(ev1527_decoder_t *d, bool level, uint32_t duration_us, ev1527_frame_t *out) {
    if (level) {
        d->high_us = duration_us;
        return false;
    }
    uint32_t h = d->high_us;
    d->high_us = 0;
    if (h == 0) {
        d->nbits = -1;
        return false;
    }
    return feed_pair(d, h, duration_us, out);
}
