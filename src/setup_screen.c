#include "setup_screen.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "ev1527.h"
#include "ili9341.h"
#include "remotes.h"

#define FONT (&font_terminus_bold_24)
#define COLS 26
#define CELL_COLS 13
#define MARGIN_X 4

// Screen items: title, 16 user cells, last code line.
#define ITEM_TITLE 0
#define ITEM_USER0 1
#define ITEM_LAST (ITEM_USER0 + NUM_USERS)
#define NUM_ITEMS (ITEM_LAST + 1)

typedef struct {
    bool valid;
    char text[COLS + 1];
    uint16_t fg, bg;
} drawn_t;

static drawn_t drawn[NUM_ITEMS];
static char message[COLS + 1];
static uint32_t message_until_us;

void setup_screen_init(void) {
    memset(drawn, 0, sizeof drawn);
    message[0] = 0;
    ili9341_fill_rect(0, 0, ILI9341_WIDTH, ILI9341_HEIGHT, COLOR_BLACK);
}

void setup_screen_message(const char *text, uint32_t now_us, uint32_t duration_us) {
    snprintf(message, sizeof message, "%s", text);
    message_until_us = now_us + duration_us;
}

// Draws text padded with spaces to `cols` columns, if different from last time.
// Returns true if it was redrawn.
static bool put_item(int item, int x, int y, int cols, const char *text, uint16_t fg, uint16_t bg) {
    char padded[COLS + 1];
    snprintf(padded, sizeof padded, "%-*.*s", cols, cols, text);
    drawn_t *d = &drawn[item];
    if (d->valid && d->fg == fg && d->bg == bg && strcmp(d->text, padded) == 0) {
        return false;
    }
    ili9341_draw_text(x, y, padded, FONT, fg, bg);
    d->valid = true;
    d->fg = fg;
    d->bg = bg;
    strcpy(d->text, padded);
    return true;
}

// Title row spans the full width, including the margins.
static void put_title(const char *text, uint16_t fg, uint16_t bg) {
    if (put_item(ITEM_TITLE, MARGIN_X, 0, COLS, text, fg, bg)) {
        int right = MARGIN_X + COLS * FONT->width;
        ili9341_fill_rect(0, 0, MARGIN_X, FONT->height, bg);
        ili9341_fill_rect(right, 0, ILI9341_WIDTH - right, FONT->height, bg);
    }
}

void setup_screen_render(const setup_state_t *s, uint32_t now_us) {
    int row_h = FONT->height;

    // Title or message. Signed difference handles timer wraparound.
    if (message[0] && (int32_t)(message_until_us - now_us) > 0) {
        put_title(message, COLOR_BLACK, COLOR_YELLOW);
    } else {
        message[0] = 0;
        int taught = 0;
        for (int i = 0; i < NUM_USERS; i++) {
            taught += s->users[i] != USER_EMPTY;
        }
        char title[48];
        snprintf(title, sizeof title, "SETUP          remotes %2d", taught);
        put_title(title, COLOR_WHITE, COLOR_NAVY);
    }

    int highlight = s->have_last ? users_find_id(s->users, EV1527_ID(s->last_code)) : -1;
    for (int i = 0; i < NUM_USERS; i++) {
        uint32_t code = s->users[i];
        bool sel = i == s->selected;
        char cell[32];
        if (code == USER_EMPTY) {
            snprintf(cell, sizeof cell, "%c%02d ----- --%c", sel ? '[' : ' ', i + 1, sel ? ']' : ' ');
        } else {
            snprintf(cell, sizeof cell, "%c%02d %05" PRIX32 " %s%c", sel ? '[' : ' ', i + 1, EV1527_ID(code),
                     remote_type_name(remote_type_from_red(EV1527_BUTTONS(code))), sel ? ']' : ' ');
        }
        uint16_t fg = code == USER_EMPTY ? COLOR_GRAY : COLOR_WHITE;
        uint16_t bg = COLOR_BLACK;
        if (i == highlight) {
            fg = COLOR_BLACK;
            bg = COLOR_YELLOW;
        }
        int x = MARGIN_X + (i / 8) * CELL_COLS * FONT->width;
        int y = (1 + i % 8) * row_h;
        put_item(ITEM_USER0 + i, x, y, CELL_COLS, cell, fg, bg);
    }

    char last[48];
    if (s->have_last) {
        uint32_t btn = EV1527_BUTTONS(s->last_code);
        remote_type_t type = remote_type_from_red(btn);
        snprintf(last, sizeof last, "Last %05" PRIX32 " btn %" PRIX32 " %s", EV1527_ID(s->last_code), btn,
                 type == REMOTE_UNKNOWN ? "not RED" : remote_type_name(type));
    } else {
        snprintf(last, sizeof last, "Last: none");
    }
    put_item(ITEM_LAST, MARGIN_X, 9 * row_h, COLS, last, COLOR_WHITE, COLOR_BLACK);
}
