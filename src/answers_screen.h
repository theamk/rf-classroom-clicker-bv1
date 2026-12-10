// Normal mode screen, 12x24 font (20 columns x 13 rows):
//
//   row 0      "SHOW  3/12 85%  1:23"  mode, answered/assigned, battery
//              (85+ while charging from USB), time since clear all; or a
//              temporary message. Red when the battery is critically low.
//   rows 2-9   answers in order of first press, left column then right:
//              "05 A 12.3"  user, answer (in its color), last press time in
//              seconds (minutes, "16m", after 1000 s)
//   row 12     status: low battery warning, last ignored press, or a hint

#ifndef ANSWERS_SCREEN_H
#define ANSWERS_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

#include "answers.h"
#include "battery_logic.h"
#include "font.h"

#define ANSWERS_SCREEN_FONT (&font_terminus_bold_24)

// Sets the status line.
void answers_screen_status(const char *text, uint16_t color);

// Redraws whatever changed since the last call. Call
// screen_reset(ANSWERS_SCREEN_FONT) first when switching to this screen.
// battery may be NULL (no battery sensing).
void answers_screen_render(const answers_t *a, const uint32_t users[NUM_USERS], bool mask,
                           const battery_info_t *battery, uint64_t now_us);

#endif
