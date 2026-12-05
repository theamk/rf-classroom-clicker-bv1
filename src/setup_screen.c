#include "setup_screen.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "ev1527.h"
#include "remotes.h"
#include "screen.h"

#define CELL_COLS 13
#define ITEM_USER0 1
#define ITEM_LAST (ITEM_USER0 + NUM_USERS)

void setup_screen_render(const setup_state_t *s, uint64_t now_us) {
    int taught = 0;
    for (int i = 0; i < NUM_USERS; i++) {
        taught += s->users[i] != USER_EMPTY;
    }
    char title[48];
    snprintf(title, sizeof title, "SETUP          remotes %2d", taught);
    screen_title(title, COLOR_WHITE, COLOR_NAVY, now_us);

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
        screen_put(ITEM_USER0 + i, (i / 8) * CELL_COLS, 1 + i % 8, CELL_COLS, cell, fg, bg);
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
    screen_put(ITEM_LAST, 0, 9, SCREEN_COLS, last, COLOR_WHITE, COLOR_BLACK);
}
