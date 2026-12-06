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
