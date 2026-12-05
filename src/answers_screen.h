// Normal mode screen:
//
//   row 0     "SHOW   3/12 answered  1:23"  mode, answered/assigned, time
//             since clear all; or a temporary message
//   rows 1-8  answers in order of first press, left column then right:
//             "05 A  12.3s"  user, answer (in its color), last press time
//   row 9     status: last ignored press, or a hint

#ifndef ANSWERS_SCREEN_H
#define ANSWERS_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

#include "answers.h"

// Sets the status line (row 9).
void answers_screen_status(const char *text, uint16_t color);

// Redraws whatever changed since the last call. Call screen_reset() first
// when switching to this screen.
void answers_screen_render(const answers_t *a, const uint32_t users[NUM_USERS], bool mask, uint64_t now_us);

#endif
