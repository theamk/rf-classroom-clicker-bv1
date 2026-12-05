// Setup mode screen:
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

// Redraws whatever changed since the last call. Call screen_reset() first
// when switching to this screen.
void setup_screen_render(const setup_state_t *s, uint64_t now_us);

#endif
