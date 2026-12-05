// EV1527 OOK frame decoder.
//
// Frame format (T = base period, typically 250-450 us, differs per remote):
//   sync:  high 1T, low 31T
//   24 data bits, MSB first: "0" = high 1T + low 3T, "1" = high 3T + low 1T
// The top 20 bits are the remote's unique ID, the low 4 bits are the buttons.
// The remote repeats the frame for as long as a button is held.
//
// The decoder is hardware-independent: feed it pulse levels and durations.
// It validates timing only; callers should require repeated identical frames
// before trusting a code, since receiver noise occasionally forms valid frames.

#ifndef EV1527_H
#define EV1527_H

#include <stdbool.h>
#include <stdint.h>

#define EV1527_BITS 24
#define EV1527_ID(code) ((code) >> 4)
#define EV1527_BUTTONS(code) ((code) & 0xFu)

typedef struct {
    uint32_t code;  // 24-bit code word
    uint32_t t_us;  // measured base period T
} ev1527_frame_t;

typedef struct {
    uint32_t high_us;  // pending high pulse (0 = none)
    int nbits;         // bits received so far, -1 = waiting for sync
    uint32_t bits;
    uint32_t t_us;     // T estimated from the sync pulse
    uint32_t period_sum;
} ev1527_decoder_t;

void ev1527_init(ev1527_decoder_t *d);

// Feed one pulse. Returns true and fills *out when a complete frame is decoded.
bool ev1527_feed(ev1527_decoder_t *d, bool level, uint32_t duration_us, ev1527_frame_t *out);

#endif
