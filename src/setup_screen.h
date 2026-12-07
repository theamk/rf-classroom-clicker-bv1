// Setup mode screen, 8x16 font (30 columns x 20 rows):
//
//   row 0           title, or a temporary message
//   rows 2,4..16    users 1-8 (left column) and 9-16 (right column), matching
//                   the LED bars beside the screen:
//                   "[01 716D6 T1]" selected user is in brackets; the user
//                   owning the last received code is highlighted
//   row 18          hint: which buttons assign and exit
//   row 19          last received code

#ifndef SETUP_SCREEN_H
#define SETUP_SCREEN_H

#include <stdint.h>

#include "font.h"
#include "setup.h"

#define SETUP_SCREEN_FONT (&font_terminus_16)

// Redraws whatever changed since the last call. Call
// screen_reset(SETUP_SCREEN_FONT) first when switching to this screen.
void setup_screen_render(const setup_state_t *s, uint64_t now_us);

#endif
