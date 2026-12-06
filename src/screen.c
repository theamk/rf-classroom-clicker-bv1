#include "screen.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    bool valid;
    char text[SCREEN_MAX_COLS + 1];
    uint16_t fg, bg;
} drawn_t;

static const font_t *font = &font_terminus_bold_24;
static int cols, rows;
static int margin_x, margin_y;  // centers the grid on the screen
static drawn_t drawn[SCREEN_MAX_ITEMS];
static char message[SCREEN_MAX_COLS + 1];
static uint64_t message_until_us;

void screen_reset(const font_t *f) {
    font = f;
    cols = ILI9341_WIDTH / font->width;
    if (cols > SCREEN_MAX_COLS) {
        cols = SCREEN_MAX_COLS;
    }
    rows = ILI9341_HEIGHT / font->height;
    margin_x = (ILI9341_WIDTH - cols * font->width) / 2;
    margin_y = (ILI9341_HEIGHT - rows * font->height) / 2;
    memset(drawn, 0, sizeof drawn);
    ili9341_fill_rect(0, 0, ILI9341_WIDTH, ILI9341_HEIGHT, COLOR_BLACK);
}

int screen_cols(void) {
    return cols;
}

int screen_rows(void) {
    return rows;
}

static bool put(int item, int col, int row, int ncols, const char *text, uint16_t fg, uint16_t bg) {
    if (item < 0 || item >= SCREEN_MAX_ITEMS) {
        return false;
    }
    if (ncols > cols - col) {
        ncols = cols - col;
    }
    if (ncols <= 0) {
        return false;
    }
    char padded[SCREEN_MAX_COLS + 1];
    snprintf(padded, sizeof padded, "%-*.*s", ncols, ncols, text);
    drawn_t *d = &drawn[item];
    if (d->valid && d->fg == fg && d->bg == bg && strcmp(d->text, padded) == 0) {
        return false;
    }
    ili9341_draw_text(margin_x + col * font->width, margin_y + row * font->height, padded, font, fg, bg);
    d->valid = true;
    d->fg = fg;
    d->bg = bg;
    strcpy(d->text, padded);
    return true;
}

void screen_put(int item, int col, int row, int ncols, const char *text, uint16_t fg, uint16_t bg) {
    put(item, col, row, ncols, text, fg, bg);
}

void screen_title(const char *text, uint16_t fg, uint16_t bg, uint64_t now_us) {
    if (message[0] && now_us < message_until_us) {
        text = message;
        fg = COLOR_BLACK;
        bg = COLOR_YELLOW;
    } else {
        message[0] = 0;
    }
    if (put(0, 0, 0, cols, text, fg, bg)) {
        // extend the bar to the screen edges
        int right = margin_x + cols * font->width;
        ili9341_fill_rect(0, 0, ILI9341_WIDTH, margin_y, bg);
        ili9341_fill_rect(0, margin_y, margin_x, font->height, bg);
        ili9341_fill_rect(right, margin_y, ILI9341_WIDTH - right, font->height, bg);
    }
}

void screen_message(const char *text, uint64_t now_us, uint32_t duration_us) {
    snprintf(message, sizeof message, "%s", text);
    message_until_us = now_us + duration_us;
}
