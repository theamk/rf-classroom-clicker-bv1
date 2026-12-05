#include "setup.h"

#include <string.h>

#include "ev1527.h"
#include "remotes.h"

void setup_init(setup_state_t *s, const uint32_t users[NUM_USERS]) {
    memcpy(s->users, users, sizeof s->users);
    s->selected = 0;
    s->have_last = false;
    s->last_code = 0;
    s->changed = false;
}

void setup_on_press(setup_state_t *s, uint32_t code) {
    s->have_last = true;
    s->last_code = code;
}

void setup_select_prev(setup_state_t *s) {
    s->selected = (s->selected + NUM_USERS - 1) % NUM_USERS;
}

void setup_select_next(setup_state_t *s) {
    s->selected = (s->selected + 1) % NUM_USERS;
}

teach_result_t setup_teach(setup_state_t *s, int *moved_from) {
    *moved_from = -1;
    if (!s->have_last) {
        return TEACH_NO_CODE;
    }
    if (remote_type_from_red(EV1527_BUTTONS(s->last_code)) == REMOTE_UNKNOWN) {
        return TEACH_NOT_RED;
    }
    int prev = users_find_id(s->users, EV1527_ID(s->last_code));
    if (prev >= 0 && prev != s->selected) {
        s->users[prev] = USER_EMPTY;
        *moved_from = prev;
    }
    if (s->users[s->selected] != s->last_code) {
        s->users[s->selected] = s->last_code;
        s->changed = true;
    }
    if (*moved_from >= 0) {
        s->changed = true;
    }
    return TEACH_OK;
}

int users_find_id(const uint32_t users[NUM_USERS], uint32_t id) {
    for (int i = 0; i < NUM_USERS; i++) {
        if (users[i] != USER_EMPTY && EV1527_ID(users[i]) == id) {
            return i;
        }
    }
    return -1;
}
