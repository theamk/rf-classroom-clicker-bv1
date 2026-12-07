#include "led_frame.h"

#include <string.h>

static const rgb_t answer_colors[] = {
    [ANSWER_A] = {255, 0, 0},
    [ANSWER_B] = {0, 255, 0},
    [ANSWER_C] = {0, 0, 255},
};
static const rgb_t white = {255, 255, 255};

static rgb_t scaled(rgb_t c, uint8_t level) {
    return (rgb_t){c.r * level / 255, c.g * level / 255, c.b * level / 255};
}

static void fill(rgb_t *leds, int n, rgb_t c) {
    for (int i = 0; i < n; i++) {
        leds[i] = c;
    }
}

void led_frame_off(rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]) {
    memset(student, 0, NUM_USERS * sizeof(rgb_t));
    memset(teacher, 0, NUM_USERS * sizeof(rgb_t));
}

void led_frame_answers(const answers_t *a, bool mask, rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]) {
    led_frame_off(student, teacher);
    for (int i = 0; i < NUM_USERS; i++) {
        const user_answer_t *u = &a->users[i];
        if (!u->answered) {
            continue;
        }
        rgb_t color = answer_colors[u->answer];
        student[i] = scaled(mask ? white : color, LED_LEVEL_STUDENT);
        teacher[i] = scaled(color, LED_LEVEL_TEACHER);
    }
}

bool led_frame_test(uint32_t elapsed_ms, rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]) {
    static const rgb_t test_colors[] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}};
    led_frame_off(student, teacher);
    if (elapsed_ms >= LED_TEST_MS) {
        return false;
    }
    uint32_t sweep_ms = NUM_USERS * LED_TEST_STEP_MS;
    if (elapsed_ms < sweep_ms) {
        int user = elapsed_ms / LED_TEST_STEP_MS;
        student[user] = scaled(white, LED_LEVEL_STUDENT);
        teacher[user] = scaled(white, LED_LEVEL_TEACHER);
    } else {
        rgb_t c = test_colors[(elapsed_ms - sweep_ms) / LED_TEST_COLOR_MS];
        fill(student, NUM_USERS, scaled(c, LED_LEVEL_STUDENT));
        fill(teacher, NUM_USERS, scaled(c, LED_LEVEL_TEACHER));
    }
    return true;
}

static uint32_t channel_sum(const rgb_t *leds, int n) {
    uint32_t sum = 0;
    for (int i = 0; i < n; i++) {
        sum += leds[i].r + leds[i].g + leds[i].b;
    }
    return sum;
}

uint32_t led_current_ma(const rgb_t *leds, int n) {
    return channel_sum(leds, n) * LED_MA_PER_CHANNEL / 255;
}

void led_limit_current(rgb_t *leds, int n, uint32_t budget_ma) {
    uint32_t sum = channel_sum(leds, n);
    // sum * LED_MA_PER_CHANNEL / 255 > budget_ma, without rounding down
    uint32_t limit = budget_ma * 255;
    if (sum * LED_MA_PER_CHANNEL <= limit) {
        return;
    }
    uint32_t den = sum * LED_MA_PER_CHANNEL;
    for (int i = 0; i < n; i++) {
        leds[i].r = leds[i].r * limit / den;
        leds[i].g = leds[i].g * limit / den;
        leds[i].b = leds[i].b * limit / den;
    }
}

// --- Blink LEDs ---

static uint32_t xorshift32(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return *state = x;
}

// Fully saturated color of the given hue (0-1535) at the given level.
static rgb_t hue_color(uint32_t hue, uint8_t level) {
    uint32_t f = hue % 256;
    uint8_t up = f * level / 255, down = (255 - f) * level / 255;
    switch (hue / 256) {
    case 0: return (rgb_t){level, up, 0};
    case 1: return (rgb_t){down, level, 0};
    case 2: return (rgb_t){0, level, up};
    case 3: return (rgb_t){0, down, level};
    case 4: return (rgb_t){up, 0, level};
    default: return (rgb_t){level, 0, down};
    }
}

void blink_start(blink_t *b, uint32_t seed) {
    uint32_t state = seed ? seed : 0x12345678u;
    for (int i = 0; i < 4; i++) {
        xorshift32(&state);  // mix in the seed
    }
    for (int i = 0; i < NUM_USERS; i++) {
        b->student[i] = hue_color(xorshift32(&state) % 1536, LED_LEVEL_STUDENT);
        b->teacher[i] = hue_color(xorshift32(&state) % 1536, LED_LEVEL_TEACHER);
    }
    b->active = true;
    b->running_off = false;
}

void blink_long(blink_t *b, uint32_t now_ms) {
    if (b->active && !b->running_off) {
        b->running_off = true;
        b->runoff_start_ms = now_ms;
    }
}

void blink_release(blink_t *b) {
    if (!b->running_off) {
        b->active = false;
    }
}

void blink_cancel(blink_t *b) {
    b->active = false;
    b->running_off = false;
}

bool blink_frame(blink_t *b, uint32_t now_ms, rgb_t student[NUM_USERS], rgb_t teacher[NUM_USERS]) {
    if (!b->active) {
        return false;
    }
    memcpy(student, b->student, sizeof b->student);
    memcpy(teacher, b->teacher, sizeof b->teacher);
    if (!b->running_off) {
        return true;
    }
    // pairs dark: 1 at the start, one more every step; after the last pair,
    // stay all dark for one more step, then end
    uint32_t pairs = 1 + (now_ms - b->runoff_start_ms) / BLINK_RUNOFF_STEP_MS;
    if (pairs > NUM_USERS / 2 + 1) {
        blink_cancel(b);
        return false;
    }
    for (uint32_t k = 0; k < pairs && k < NUM_USERS / 2; k++) {
        int lo = NUM_USERS / 2 - 1 - k, hi = NUM_USERS / 2 + k;
        student[lo] = student[hi] = teacher[lo] = teacher[hi] = (rgb_t){0, 0, 0};
    }
    return true;
}
