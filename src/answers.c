#include "answers.h"

#include <string.h>

#include "ev1527.h"

void answers_clear_all(answers_t *a, uint64_t now_us) {
    memset(a, 0, sizeof *a);
    a->start_us = now_us;
}

press_result_t answers_on_press(answers_t *a, const uint32_t users[NUM_USERS], uint32_t code,
                                uint64_t press_us, int *user) {
    *user = users_find_id(users, EV1527_ID(code));
    if (*user < 0) {
        return PRESS_UNKNOWN_REMOTE;
    }
    remote_type_t type = remote_type_from_red(EV1527_BUTTONS(users[*user]));
    answer_t answer = remote_answer(type, EV1527_BUTTONS(code));
    if (answer == ANSWER_NONE) {
        return PRESS_BAD_BUTTON;
    }
    user_answer_t *u = &a->users[*user];
    if (!u->answered) {
        u->answered = true;
        u->order = a->next_order++;
    }
    u->answer = answer;
    u->elapsed_us = press_us > a->start_us ? press_us - a->start_us : 0;
    return PRESS_ACCEPTED;
}

int answers_in_order(const answers_t *a, int out[NUM_USERS]) {
    int n = 0;
    for (int i = 0; i < NUM_USERS; i++) {
        if (!a->users[i].answered) {
            continue;
        }
        // insertion sort by order
        int j = n++;
        while (j > 0 && a->users[out[j - 1]].order > a->users[i].order) {
            out[j] = out[j - 1];
            j--;
        }
        out[j] = i;
    }
    return n;
}

int answers_clear_first(answers_t *a) {
    int order[NUM_USERS];
    if (answers_in_order(a, order) == 0) {
        return -1;
    }
    a->users[order[0]].answered = false;
    return order[0];
}
