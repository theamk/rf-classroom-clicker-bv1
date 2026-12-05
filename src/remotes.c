#include "remotes.h"

// Button bits for answers A, B, C; 0 = button not present.
static const uint8_t answer_bits[][3] = {
    [REMOTE_UNKNOWN] = {0, 0, 0},
    [REMOTE_T1] = {2, 4, 1},
    [REMOTE_T2] = {4, 2, 0},
    [REMOTE_T3] = {8, 4, 2},
};

remote_type_t remote_type_from_red(uint32_t buttons) {
    for (int t = REMOTE_T1; t <= REMOTE_T3; t++) {
        if (buttons == answer_bits[t][ANSWER_A]) {
            return (remote_type_t)t;
        }
    }
    return REMOTE_UNKNOWN;
}

answer_t remote_answer(remote_type_t type, uint32_t buttons) {
    if (type == REMOTE_UNKNOWN || buttons == 0) {
        return ANSWER_NONE;
    }
    for (int a = ANSWER_A; a <= ANSWER_C; a++) {
        if (buttons == answer_bits[type][a]) {
            return (answer_t)a;
        }
    }
    return ANSWER_NONE;
}

const char *remote_type_name(remote_type_t type) {
    switch (type) {
    case REMOTE_T1: return "T1";
    case REMOTE_T2: return "T2";
    case REMOTE_T3: return "T3";
    default: return "??";
    }
}
