// Setup mode screen (landscape 320x240, 12x24 font, 26 columns x 10 rows):
//
//   row 0     title, or a temporary message
//   rows 1-8  users 1-8 (left column) and 9-16 (right column):
//             "[01 716D6 T1]" selected user is in brackets; the user owning
//             the last received code is highlighted
//   row 9     last received code

#ifndef SETUP_SCREEN_H
#define SETUP_SCREEN_H

#include <stdint.h>

#include "setup.h"

void setup_screen_init(void);
// Shows a message in the title row until time now_us + duration_us.
void setup_screen_message(const char *text, uint32_t now_us, uint32_t duration_us);
// Redraws whatever changed since the last call.
void setup_screen_render(const setup_state_t *s, uint32_t now_us);

#endif
