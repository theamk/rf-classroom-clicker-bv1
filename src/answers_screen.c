#include "answers_screen.h"

#include <stdio.h>

#include "screen.h"

#define CELL_COLS 13
#define ITEM_CELL0 1
#define ITEM_STATUS (ITEM_CELL0 + NUM_USERS)

static char status[SCREEN_COLS + 1];
static uint16_t status_color = COLOR_GRAY;

void answers_screen_status(const char *text, uint16_t color) {
    snprintf(status, sizeof status, "%s", text);
    status_color = color;
}

static void format_elapsed(char *buf, size_t len, uint64_t us) {
    uint32_t tenths = (uint32_t)(us / 100000);
    if (tenths < 10000) {
        snprintf(buf, len, "%lu.%lus", (unsigned long)(tenths / 10), (unsigned long)(tenths % 10));
    } else {
        snprintf(buf, len, "%lum", (unsigned long)(tenths / 600));
    }
}

void answers_screen_render(const answers_t *a, const uint32_t users[NUM_USERS], bool mask, uint64_t now_us) {
    static const char letters[] = {'A', 'B', 'C'};
    static const uint16_t colors[] = {COLOR_ANSWER_A, COLOR_ANSWER_B, COLOR_ANSWER_C};

    int order[NUM_USERS];
    int n = answers_in_order(a, order);
    int assigned = 0;
    for (int i = 0; i < NUM_USERS; i++) {
        assigned += users[i] != USER_EMPTY;
    }

    uint32_t secs = (uint32_t)((now_us - a->start_us) / 1000000);
    char title[48];
    snprintf(title, sizeof title, "%s  %2d/%-2d answered %2lu:%02lu", mask ? "MASK" : "SHOW", n, assigned,
             (unsigned long)(secs / 60 % 100), (unsigned long)(secs % 60));
    screen_title(title, COLOR_WHITE, mask ? COLOR_GRAY : COLOR_NAVY, now_us);

    for (int p = 0; p < NUM_USERS; p++) {
        char cell[32] = "";
        uint16_t fg = COLOR_WHITE;
        if (p < n) {
            const user_answer_t *u = &a->users[order[p]];
            char elapsed[16];
            format_elapsed(elapsed, sizeof elapsed, u->elapsed_us);
            snprintf(cell, sizeof cell, " %02d %c %6s", order[p] + 1, letters[u->answer], elapsed);
            fg = colors[u->answer];
        }
        screen_put(ITEM_CELL0 + p, (p / 8) * CELL_COLS, 1 + p % 8, CELL_COLS, cell, fg, COLOR_BLACK);
    }

    if (assigned == 0) {
        screen_put(ITEM_STATUS, 0, 9, SCREEN_COLS, "No remotes: press SETUP", COLOR_YELLOW, COLOR_BLACK);
    } else {
        screen_put(ITEM_STATUS, 0, 9, SCREEN_COLS, status, status_color, COLOR_BLACK);
    }
}
