// What the WS2812 lights show. Hardware-independent.
//
// Each strip has one light per user (index = user). Student-facing lights
// show white when answers are masked, otherwise the answer color; teacher-
// facing lights always show the answer color at half brightness.

#ifndef LED_FRAME_H
#define LED_FRAME_H

#include <stdbool.h>
#include <stdint.h>

#include "answers.h"
#include "setup.h"

typedef struct {
    uint8_t r, g, b;
} rgb_t;

// Channel levels before current limiting (0-255).
#define LED_LEVEL_STUDENT 160
#define LED_LEVEL_TEACHER (LED_LEVEL_STUDENT / 2)

// Current estimate: one color channel at 255 draws about this much.
#define LED_MA_PER_CHANNEL 20
// Budget for all LEDs together, leaving the rest of the USB port's ~500 mA
// for the Pico, the screen and the LEDs' own idle current.
#define LED_CURRENT_BUDGET_MA 300

// LED test: users 1-16 lit in turn, then all red, green, blue, white.
#define LED_TEST_STEP_MS 100
#define LED_TEST_COLOR_MS 500
#define LED_TEST_MS (NUM_USERS * LED_TEST_STEP_MS + 4 * LED_TEST_COLOR_MS)

void led_frame_answers(const answers_t *a, bool mask, rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]);

// Fills the test animation frame; returns false once the test is over.
bool led_frame_test(uint32_t elapsed_ms, rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]);

void led_frame_off(rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]);

// Estimated current of n LEDs, in mA.
uint32_t led_current_ma(const rgb_t *leds, int n);

// Scales all n LEDs down evenly so the estimated current fits budget_ma.
void led_limit_current(rgb_t *leds, int n, uint32_t budget_ma);

#endif
