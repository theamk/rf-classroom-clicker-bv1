#include "leds.h"

#include "hardware/pio.h"
#include "pins.h"
#include "ws2812.pio.h"

#ifndef LEDS_STUDENT_REVERSED
#define LEDS_STUDENT_REVERSED 0
#endif
#ifndef LEDS_TEACHER_LEFT_REVERSED
#define LEDS_TEACHER_LEFT_REVERSED 0
#endif
#ifndef LEDS_TEACHER_RIGHT_REVERSED
#define LEDS_TEACHER_RIGHT_REVERSED 0
#endif

#define BAR_LEN (NUM_USERS / 2)

static PIO led_pio = pio0;  // shared with the radio receiver
static uint sm_student, sm_teacher;

void leds_init(void) {
    uint offset = pio_add_program(led_pio, &ws2812_program);
    sm_student = pio_claim_unused_sm(led_pio, true);
    sm_teacher = pio_claim_unused_sm(led_pio, true);
    ws2812_program_init(led_pio, sm_student, offset, PIN_LEDS_STUDENT);
    ws2812_program_init(led_pio, sm_teacher, offset, PIN_LEDS_TEACHER);
    leds_off();
}

static int student_pos(int user) {
    return LEDS_STUDENT_REVERSED ? NUM_USERS - 1 - user : user;
}

static int teacher_pos(int user) {
    if (user < BAR_LEN) {
        return LEDS_TEACHER_LEFT_REVERSED ? BAR_LEN - 1 - user : user;
    }
    int i = user - BAR_LEN;
    return BAR_LEN + (LEDS_TEACHER_RIGHT_REVERSED ? BAR_LEN - 1 - i : i);
}

static void send(uint sm, const rgb_t *leds) {
    for (int i = 0; i < NUM_USERS; i++) {
        uint32_t grb = ((uint32_t)leds[i].g << 16) | ((uint32_t)leds[i].r << 8) | leds[i].b;
        pio_sm_put_blocking(led_pio, sm, grb << 8);
    }
}

void leds_show(const rgb_t student[NUM_USERS], const rgb_t teacher[NUM_USERS]) {
    // both strips in one buffer, so the current limit applies to the total
    rgb_t buf[2 * NUM_USERS];
    for (int u = 0; u < NUM_USERS; u++) {
        buf[student_pos(u)] = student[u];
        buf[NUM_USERS + teacher_pos(u)] = teacher[u];
    }
    led_limit_current(buf, 2 * NUM_USERS, LED_CURRENT_BUDGET_MA);
    send(sm_student, buf);
    send(sm_teacher, buf + NUM_USERS);
}

void leds_off(void) {
    rgb_t student[NUM_USERS], teacher[NUM_USERS];
    led_frame_off(student, teacher);
    leds_show(student, teacher);
}
