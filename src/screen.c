#include "screen.h"

#include <stdio.h>
#include <string.h>

#define FONT (&font_terminus_bold_24)
#define MARGIN_X 4

typedef struct {
    bool valid;
    char text[SCREEN_COLS + 1];
    uint16_t fg, bg;
} drawn_t;

static drawn_t drawn[SCREEN_MAX_ITEMS];
static char message[SCREEN_COLS + 1];
static uint64_t message_until_us;

void screen_reset(void) {
    memset(drawn, 0, sizeof drawn);
    ili9341_fill_rect(0, 0, ILI9341_WIDTH, ILI9341_HEIGHT, COLOR_BLACK);
}

static bool put(int item, int col, int row, int cols, const char *text, uint16_t fg, uint16_t bg) {
    if (item < 0 || item >= SCREEN_MAX_ITEMS) {
        return false;
    }
    char padded[SCREEN_COLS + 1];
    snprintf(padded, sizeof padded, "%-*.*s", cols, cols, text);
    drawn_t *d = &drawn[item];
    if (d->valid && d->fg == fg && d->bg == bg && strcmp(d->text, padded) == 0) {
        return false;
    }
    ili9341_draw_text(MARGIN_X + col * FONT->width, row * FONT->height, padded, FONT, fg, bg);
    d->valid = true;
    d->fg = fg;
    d->bg = bg;
    strcpy(d->text, padded);
    return true;
}

void screen_put(int item, int col, int row, int cols, const char *text, uint16_t fg, uint16_t bg) {
    put(item, col, row, cols, text, fg, bg);
}

void screen_title(const char *text, uint16_t fg, uint16_t bg, uint64_t now_us) {
    if (message[0] && now_us < message_until_us) {
        text = message;
        fg = COLOR_BLACK;
        bg = COLOR_YELLOW;
    } else {
        message[0] = 0;
    }
    if (put(0, 0, 0, SCREEN_COLS, text, fg, bg)) {
        // extend the bar into the side margins
        int right = MARGIN_X + SCREEN_COLS * FONT->width;
        ili9341_fill_rect(0, 0, MARGIN_X, FONT->height, bg);
        ili9341_fill_rect(right, 0, ILI9341_WIDTH - right, FONT->height, bg);
    }
}

void screen_message(const char *text, uint64_t now_us, uint32_t duration_us) {
    snprintf(message, sizeof message, "%s", text);
    message_until_us = now_us + duration_us;
}
