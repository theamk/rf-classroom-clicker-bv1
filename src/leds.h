// WS2812 strips: student-facing on PIN_LEDS_STUDENT, teacher-facing on
// PIN_LEDS_TEACHER, one light per user on each.
//
// The teacher strip is two 8-LED bars chained: left bar (users 1-8) then
// right bar (users 9-16), each top to bottom. If a bar is wired the other
// way round, set LEDS_TEACHER_LEFT_REVERSED / LEDS_TEACHER_RIGHT_REVERSED
// (or LEDS_STUDENT_REVERSED) to 1, e.g. in build_flags.

#ifndef LEDS_H
#define LEDS_H

#include "led_frame.h"

void leds_init(void);

// Sends a frame to both strips, limited to LED_CURRENT_BUDGET_MA in total.
void leds_show(const rgb_t student[NUM_USERS], const rgb_t teacher[NUM_USERS]);

void leds_off(void);

#endif
