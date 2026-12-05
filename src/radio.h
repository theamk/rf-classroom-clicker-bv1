// EV1527 433 MHz remote receiver.
//
// A SYN480R OOK receiver (powered from 3.3 V) feeds PIN_RADIO_RX. A PIO state
// machine timestamps every pulse; the PIO interrupt handler runs the EV1527
// decoder and queues complete frames. radio_poll() turns frames into
// press/release events and logs them over USB serial, one per line:
//
//   PRESS code=0x123458 id=0x12345 btn=0x8 T=320us
//   RELEASE code=0x123458 frames=7 dur=310ms
//   STATS pulses=8123/s high=48% frames=0
//
// A press is reported only after RADIO_MIN_FRAMES identical frames, which
// rejects codes that noise happens to form. A release is reported when no
// frame with that code has arrived for RADIO_RELEASE_TIMEOUT_MS.
//
// STATS is printed every 10 s: the rate of pulses seen on the pin (thousands
// per second from receiver noise when idle; 0 means a wiring problem), the
// share of samples in which the pin was high, and the number of frames
// decoded in that interval.

#ifndef RADIO_H
#define RADIO_H

#include <stdbool.h>
#include <stdint.h>

#define RADIO_MIN_FRAMES 2
#define RADIO_RELEASE_TIMEOUT_MS 250

// Called from radio_poll() for each confirmed press, with the time of the
// press's first frame.
typedef void (*radio_press_cb_t)(uint32_t code, uint64_t first_frame_us);

void radio_init(radio_press_cb_t on_press);
void radio_poll(void);
bool radio_any_held(void);

#endif
