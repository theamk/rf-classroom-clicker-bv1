#include "answers_screen.h"

#include <stdio.h>

#include "screen.h"

#define CELL_COLS 9
#define LEFT_COL 0
#define RIGHT_COL 11
#define FIRST_ROW 2
#define STATUS_ROW 12
#define ITEM_CELL0 1
#define ITEM_STATUS (ITEM_CELL0 + NUM_USERS)

static char status[SCREEN_MAX_COLS + 1];
static uint16_t status_color = COLOR_GRAY;

void answers_screen_status(const char *text, uint16_t color) {
    snprintf(status, sizeof status, "%s", text);
    status_color = color;
}

// At most 4 characters: "9.9", "12.3", "123s", "16m".
static void format_elapsed(char *buf, size_t len, uint64_t us) {
    uint32_t tenths = (uint32_t)(us / 100000);
    if (tenths < 1000) {
        snprintf(buf, len, "%lu.%lu", (unsigned long)(tenths / 10), (unsigned long)(tenths % 10));
    } else if (tenths < 10000) {
        snprintf(buf, len, "%lus", (unsigned long)(tenths / 10));
    } else {
        snprintf(buf, len, "%lum", (unsigned long)(tenths / 600 % 1000));
    }
}

void answers_screen_render(const answers_t *a, const uint32_t users[NUM_USERS], bool mask,
                           const battery_info_t *battery, uint64_t now_us) {
    static const char letters[] = {'A', 'B', 'C'};
    static const uint16_t colors[] = {COLOR_ANSWER_A, COLOR_ANSWER_B, COLOR_ANSWER_C};
    int cols = screen_cols();

    int order[NUM_USERS];
    int n = answers_in_order(a, order);
    int assigned = 0;
    for (int i = 0; i < NUM_USERS; i++) {
        assigned += users[i] != USER_EMPTY;
    }

    uint32_t secs = (uint32_t)((now_us - a->start_us) / 1000000);
    char batt[16] = "";
    if (battery) {
        int pct = battery->percent > 99 ? 99 : battery->percent;
        snprintf(batt, sizeof batt, "%2d%c", pct, battery->usb ? '+' : '%');
    }
    char title[48];
    snprintf(title, sizeof title, "%s %2d/%-2d %3s %2lu:%02lu", mask ? "MASK" : "SHOW", n, assigned, batt,
             (unsigned long)(secs / 60 % 100), (unsigned long)(secs % 60));
    uint16_t title_bg = mask ? COLOR_GRAY : COLOR_NAVY;
    if (battery && battery->critical) {
        title_bg = COLOR_RED;
    }
    screen_title(title, COLOR_WHITE, title_bg, now_us);

    for (int p = 0; p < NUM_USERS; p++) {
        char cell[32] = "";
        uint16_t fg = COLOR_WHITE;
        if (p < n) {
            const user_answer_t *u = &a->users[order[p]];
            char elapsed[16];
            format_elapsed(elapsed, sizeof elapsed, u->elapsed_us);
            snprintf(cell, sizeof cell, "%02d %c %4s", order[p] + 1, letters[u->answer], elapsed);
            fg = colors[u->answer];
        }
        int col = p < 8 ? LEFT_COL : RIGHT_COL;
        screen_put(ITEM_CELL0 + p, col, FIRST_ROW + p % 8, CELL_COLS, cell, fg, COLOR_BLACK);
    }

    if (battery && battery->critical) {
        screen_put(ITEM_STATUS, 0, STATUS_ROW, cols, "Charge battery now!", COLOR_RED, COLOR_BLACK);
    } else if (battery && battery->low) {
        screen_put(ITEM_STATUS, 0, STATUS_ROW, cols, "Battery low", COLOR_YELLOW, COLOR_BLACK);
    } else if (assigned == 0) {
        screen_put(ITEM_STATUS, 0, STATUS_ROW, cols, "0 remotes: use SETUP", COLOR_YELLOW, COLOR_BLACK);
    } else {
        screen_put(ITEM_STATUS, 0, STATUS_ROW, cols, status, status_color, COLOR_BLACK);
    }
}
