#include "radio.h"

#include <inttypes.h>
#include <stdio.h>

#include "ev1527.h"
#include "hardware/pio.h"
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "pins.h"
#include "pulse_meter.pio.h"

#define MAX_ACTIVE 32
#define FRAME_QUEUE_LEN 64
#define STATS_INTERVAL_US 10000000u

// Set to 1 (e.g. build_flags = -D LOG_RAW_FRAMES=1) to print every decoded
// frame, including unconfirmed ones. Useful for checking reception quality.
#ifndef LOG_RAW_FRAMES
#define LOG_RAW_FRAMES 0
#endif

typedef struct {
    ev1527_frame_t frame;
    uint64_t time_us;
} rx_frame_t;

typedef struct {
    bool used;
    bool confirmed;
    uint32_t code;
    uint32_t frames;
    uint64_t first_us;
    uint64_t last_us;
} active_t;

static PIO rx_pio = pio0;
static uint rx_sm;
static ev1527_decoder_t decoder;
static queue_t frame_queue;
static volatile uint32_t frames_dropped;
static volatile uint32_t pulse_count;
static active_t active[MAX_ACTIVE];
static radio_press_cb_t press_cb;

// stats
static uint32_t frame_count;
static uint32_t last_dropped;
static uint64_t stats_start_us;
static uint32_t stats_start_pulses;
static uint32_t samples, samples_high;

static void pio_rx_irq(void) {
    while (!pio_sm_is_rx_fifo_empty(rx_pio, rx_sm)) {
        uint32_t duration;
        bool level = pulse_meter_decode(pio_sm_get(rx_pio, rx_sm), &duration);
        pulse_count++;
        rx_frame_t rx;
        if (ev1527_feed(&decoder, level, duration, &rx.frame)) {
            rx.time_us = time_us_64();
            if (!queue_try_add(&frame_queue, &rx)) {
                frames_dropped++;
            }
        }
    }
}

void radio_init(radio_press_cb_t on_press) {
    press_cb = on_press;
    ev1527_init(&decoder);
    queue_init(&frame_queue, sizeof(rx_frame_t), FRAME_QUEUE_LEN);

    rx_sm = pio_claim_unused_sm(rx_pio, true);
    uint offset = pio_add_program(rx_pio, &pulse_meter_program);

    uint irq = pio_get_irq_num(rx_pio, 0);
    pio_set_irqn_source_enabled(rx_pio, 0, pio_get_rx_fifo_not_empty_interrupt_source(rx_sm), true);
    irq_set_exclusive_handler(irq, pio_rx_irq);
    irq_set_enabled(irq, true);

    pulse_meter_program_init(rx_pio, rx_sm, offset, PIN_RADIO_RX);

    stats_start_us = time_us_64();
    stats_start_pulses = pulse_count;
}

static active_t *find_or_add(uint32_t code, uint64_t now) {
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
    if (!a->confirmed && a->frames >= RADIO_MIN_FRAMES) {
        a->confirmed = true;
        printf("PRESS code=0x%06" PRIx32 " id=0x%05" PRIx32 " btn=0x%" PRIx32 " T=%" PRIu32 "us\n", code,
               EV1527_ID(code), EV1527_BUTTONS(code), rx->frame.t_us);
        if (press_cb) {
            press_cb(code, a->first_us);
        }
    }
}

static void expire_active(uint64_t now) {
    for (int i = 0; i < MAX_ACTIVE; i++) {
        active_t *a = &active[i];
        if (!a->used || now - a->last_us < RADIO_RELEASE_TIMEOUT_MS * 1000u) {
            continue;
        }
        if (a->confirmed) {
            printf("RELEASE code=0x%06" PRIx32 " frames=%" PRIu32 " dur=%" PRIu32 "ms\n", a->code, a->frames,
                   (uint32_t)((a->last_us - a->first_us) / 1000));
        }
        a->used = false;
    }
}

bool radio_any_held(void) {
    for (int i = 0; i < MAX_ACTIVE; i++) {
        if (active[i].used && active[i].confirmed) {
            return true;
        }
    }
    return false;
}

static void update_stats(uint64_t now) {
    uint32_t dropped = frames_dropped;
    if (dropped != last_dropped) {
        printf("WARN frame queue overflow, %" PRIu32 " frames dropped\n", dropped - last_dropped);
        last_dropped = dropped;
    }

    samples++;
    samples_high += gpio_get(PIN_RADIO_RX);
    if (now - stats_start_us >= STATS_INTERVAL_US) {
        uint32_t pulses = pulse_count;
        uint64_t rate = (uint64_t)(pulses - stats_start_pulses) * 1000000u / (now - stats_start_us);
        printf("STATS pulses=%" PRIu32 "/s high=%" PRIu32 "%% frames=%" PRIu32 "\n", (uint32_t)rate,
               samples_high * 100 / samples, frame_count);
        samples = samples_high = 0;
        stats_start_us = now;
        stats_start_pulses = pulses;
        frame_count = 0;
    }
}

void radio_poll(void) {
    rx_frame_t rx;
    while (queue_try_remove(&frame_queue, &rx)) {
        handle_frame(&rx);
    }
    uint64_t now = time_us_64();
    expire_active(now);
    update_stats(now);
}
