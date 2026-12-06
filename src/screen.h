// Text grid on the TFT (portrait 240x320). Each screen picks a font when it
// is shown: 12x24 gives 20 columns x 13 rows, 8x16 gives 30 x 20. Items are
// redrawn only when their text or colors change, so screens can be
// re-rendered often without flicker. Row 0 is the title bar, which can be
// temporarily replaced by a message.

#ifndef SCREEN_H
#define SCREEN_H

#include <stdbool.h>
#include <stdint.h>

#include "font.h"
#include "ili9341.h"

#define SCREEN_MAX_COLS 40
#define SCREEN_MAX_ITEMS 24  // item 0 is the title

#define COLOR_ANSWER_A COLOR_RED
#define COLOR_ANSWER_B COLOR_GREEN
#define COLOR_ANSWER_C RGB565(0, 140, 255)

// Clears the screen, selects the font and forgets what was drawn (use when
// switching screens).
void screen_reset(const font_t *font);

int screen_cols(void);
int screen_rows(void);

// Draws text at grid position, padded/truncated to `cols` columns.
void screen_put(int item, int col, int row, int cols, const char *text, uint16_t fg, uint16_t bg);

// Shows `text` in the title bar, unless a message is active.
void screen_title(const char *text, uint16_t fg, uint16_t bg, uint64_t now_us);

// Shows a message in the title bar for duration_us.
void screen_message(const char *text, uint64_t now_us, uint32_t duration_us);

#endif
