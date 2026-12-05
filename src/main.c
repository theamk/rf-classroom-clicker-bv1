// RF classroom clicker teacher station.
//
// The station currently always runs in setup mode (see README.md), shown on
// the ILI9341 TFT. Until the physical buttons are wired, they can be
// simulated over USB serial:
//   p  previous user ("Clear all")
//   n  next user ("Clear first")
//   t  teach: assign last received code to selected user (long-press "Setup")
//
// A SYN480R OOK receiver (powered from 3.3 V) feeds PIN_RADIO_RX. A PIO state
// machine timestamps every pulse; the PIO interrupt handler runs the EV1527
// decoder and queues complete frames. The main loop turns frames into
// press/release events and reports them over USB serial, one per line:
//
//   PRESS code=0x123458 id=0x12345 btn=0x8 T=320us
//   RELEASE code=0x123458 frames=7 dur=310ms
//   STATS pulses=8123/s high=48% frames=0
//
// A press is reported only after MIN_FRAMES identical frames, which rejects
// codes that noise happens to form. A release is reported when no frame with
// that code has arrived for RELEASE_TIMEOUT_MS.
//
// STATS is printed every STATS_INTERVAL_MS: the rate of pulses seen on the pin
// (thousands per second from receiver noise when idle; 0 means a wiring
// problem), the share of 1 ms samples in which the pin was high, and the
// number of frames decoded in that interval.

#include <inttypes.h>
#include <stdio.h>

#include "ev1527.h"
#include "ili9341.h"
#include "pins.h"
#include "hardware/pio.h"
#include "pico/stdio_usb.h"
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "pulse_meter.pio.h"
#include "setup.h"
#include "setup_screen.h"

#define MIN_FRAMES 2
#define RELEASE_TIMEOUT_MS 250
#define MAX_ACTIVE 32
#define FRAME_QUEUE_LEN 64
#define STATS_INTERVAL_MS 10000
#define RENDER_INTERVAL_MS 20
#define MESSAGE_MS 3000

// Set to 1 (e.g. build_flags = -D LOG_RAW_FRAMES=1) to print every decoded
// frame, including unconfirmed ones. Useful for checking reception quality.
#ifndef LOG_RAW_FRAMES
#define LOG_RAW_FRAMES 0
#endif

typedef struct {
    ev1527_frame_t frame;
    uint32_t time_us;
} rx_frame_t;

typedef struct {
    bool used;
    bool confirmed;
    uint32_t code;
    uint32_t frames;
    uint32_t first_us;
    uint32_t last_us;
} active_t;

static PIO rx_pio = pio0;
static uint rx_sm;
static ev1527_decoder_t decoder;
static queue_t frame_queue;
static volatile uint32_t frames_dropped;
static volatile uint32_t pulse_count;
static uint32_t frame_count;
static active_t active[MAX_ACTIVE];
static setup_state_t setup;

static void pio_rx_irq(void) {
    while (!pio_sm_is_rx_fifo_empty(rx_pio, rx_sm)) {
        uint32_t duration;
        bool level = pulse_meter_decode(pio_sm_get(rx_pio, rx_sm), &duration);
        pulse_count++;
        rx_frame_t rx;
        if (ev1527_feed(&decoder, level, duration, &rx.frame)) {
            rx.time_us = time_us_32();
            if (!queue_try_add(&frame_queue, &rx)) {
                frames_dropped++;
            }
        }
    }
}

static void receiver_init(void) {
    ev1527_init(&decoder);
    queue_init(&frame_queue, sizeof(rx_frame_t), FRAME_QUEUE_LEN);

    rx_sm = pio_claim_unused_sm(rx_pio, true);
    uint offset = pio_add_program(rx_pio, &pulse_meter_program);

    uint irq = pio_get_irq_num(rx_pio, 0);
    pio_set_irqn_source_enabled(rx_pio, 0, pio_get_rx_fifo_not_empty_interrupt_source(rx_sm), true);
    irq_set_exclusive_handler(irq, pio_rx_irq);
    irq_set_enabled(irq, true);

    pulse_meter_program_init(rx_pio, rx_sm, offset, PIN_RADIO_RX);
}

static active_t *find_or_add(uint32_t code, uint32_t now) {
    active_t *free_slot = NULL;
    for (int i = 0; i < MAX_ACTIVE; i++) {
        if (active[i].used && active[i].code == code) {
            return &active[i];
        }
        if (!active[i].used && !free_slot) {
            free_slot = &active[i];
        }
    }
    if (free_slot) {
        *free_slot = (active_t){.used = true, .code = code, .first_us = now, .last_us = now};
    }
    return free_slot;
}

static void handle_frame(const rx_frame_t *rx) {
    uint32_t code = rx->frame.code;
    frame_count++;
#if LOG_RAW_FRAMES
    printf("FRAME code=0x%06" PRIx32 " T=%" PRIu32 "us\n", code, rx->frame.t_us);
#endif
    active_t *a = find_or_add(code, rx->time_us);
    if (!a) {
        printf("WARN too many active codes\n");
        return;
    }
    a->frames++;
    a->last_us = rx->time_us;
    if (!a->confirmed && a->frames >= MIN_FRAMES) {
        a->confirmed = true;
        printf("PRESS code=0x%06" PRIx32 " id=0x%05" PRIx32 " btn=0x%" PRIx32 " T=%" PRIu32 "us\n",
               code, EV1527_ID(code), EV1527_BUTTONS(code), rx->frame.t_us);
        setup_on_press(&setup, code);
    }
}

static void expire_active(uint32_t now) {
    for (int i = 0; i < MAX_ACTIVE; i++) {
        active_t *a = &active[i];
        if (!a->used || now - a->last_us < RELEASE_TIMEOUT_MS * 1000u) {
            continue;
        }
        if (a->confirmed) {
            printf("RELEASE code=0x%06" PRIx32 " frames=%" PRIu32 " dur=%" PRIu32 "ms\n",
                   a->code, a->frames, (a->last_us - a->first_us) / 1000);
        }
        a->used = false;
    }
}

static void setup_teach_selected(uint32_t now) {
    char msg[48];
    int moved_from;
    switch (setup_teach(&setup, &moved_from)) {
    case TEACH_NO_CODE:
        snprintf(msg, sizeof msg, "No code received");
        break;
    case TEACH_NOT_RED:
        snprintf(msg, sizeof msg, "Not a RED button");
        break;
    default:
        if (moved_from >= 0) {
            snprintf(msg, sizeof msg, "Moved %02d -> %02d", moved_from + 1, setup.selected + 1);
        } else {
            snprintf(msg, sizeof msg, "Taught user %02d", setup.selected + 1);
        }
        break;
    }
    printf("SETUP %s\n", msg);
    setup_screen_message(msg, now, MESSAGE_MS * 1000u);
}

static void handle_serial_key(uint32_t now) {
    int c = getchar_timeout_us(0);
    switch (c) {
    case 'p': setup_select_prev(&setup); break;
    case 'n': setup_select_next(&setup); break;
    case 't': setup_teach_selected(now); break;
    default: break;
    }
}

static bool any_confirmed(void) {
    for (int i = 0; i < MAX_ACTIVE; i++) {
        if (active[i].used && active[i].confirmed) {
            return true;
        }
    }
    return false;
}

int main(void) {
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    uint32_t users[NUM_USERS];
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    setup_init(&setup, users);

    receiver_init();
    ili9341_init();
    setup_screen_init();
    uint32_t last_render_us = time_us_32();
    setup_screen_render(&setup, last_render_us);

    bool was_connected = false;
    uint32_t last_dropped = 0;
    uint32_t stats_start_us = time_us_32();
    uint32_t stats_start_pulses = pulse_count;
    uint32_t samples = 0, samples_high = 0;
    while (true) {
        bool connected = stdio_usb_connected();
        if (connected && !was_connected) {
            printf("READY ev1527 receiver on GP%d, setup mode (keys: p n t)\n", PIN_RADIO_RX);
        }
        was_connected = connected;

        rx_frame_t rx;
        while (queue_try_remove(&frame_queue, &rx)) {
            handle_frame(&rx);
        }
        expire_active(time_us_32());
        gpio_put(PICO_DEFAULT_LED_PIN, any_confirmed());

        uint32_t dropped = frames_dropped;
        if (dropped != last_dropped) {
            printf("WARN frame queue overflow, %" PRIu32 " frames dropped\n", dropped - last_dropped);
            last_dropped = dropped;
        }

        samples++;
        samples_high += gpio_get(PIN_RADIO_RX);
        uint32_t now = time_us_32();

        handle_serial_key(now);
        if (now - last_render_us >= RENDER_INTERVAL_MS * 1000u) {
            setup_screen_render(&setup, now);
            last_render_us = now;
        }
        if (now - stats_start_us >= STATS_INTERVAL_MS * 1000u) {
            uint32_t pulses = pulse_count;
            uint64_t rate = (uint64_t)(pulses - stats_start_pulses) * 1000000u / (now - stats_start_us);
            printf("STATS pulses=%" PRIu32 "/s high=%" PRIu32 "%% frames=%" PRIu32 "\n",
                   (uint32_t)rate, samples_high * 100 / samples, frame_count);
            samples = samples_high = 0;
            stats_start_us = now;
            stats_start_pulses = pulses;
            frame_count = 0;
        }
        sleep_ms(1);
    }
}
