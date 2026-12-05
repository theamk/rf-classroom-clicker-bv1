// Student answer tracking. Hardware-independent.
//
// Answers are listed in order of each student's first press since the last
// "clear all"; a student may change the answer, which updates the answer and
// the response time but keeps the position.

#ifndef ANSWERS_H
#define ANSWERS_H

#include <stdbool.h>
#include <stdint.h>

#include "remotes.h"
#include "setup.h"

typedef struct {
    bool answered;
    answer_t answer;
    uint32_t order;       // position key: lower = earlier first press
    uint64_t elapsed_us;  // time of last press since clear all
} user_answer_t;

typedef struct {
    user_answer_t users[NUM_USERS];
    uint64_t start_us;
    uint32_t next_order;
} answers_t;

typedef enum {
    PRESS_ACCEPTED,
    PRESS_UNKNOWN_REMOTE,  // remote not assigned to any user
    PRESS_BAD_BUTTON,      // unmapped button or several buttons at once
} press_result_t;

void answers_clear_all(answers_t *a, uint64_t now_us);

// Records a press; *user is set to the user index (or -1 if unknown remote).
press_result_t answers_on_press(answers_t *a, const uint32_t users[NUM_USERS], uint32_t code,
                                uint64_t press_us, int *user);

// Clears the earliest answer; returns the user index cleared, or -1 if none.
int answers_clear_first(answers_t *a);

// Fills out[] with answered user indices in order; returns their count.
int answers_in_order(const answers_t *a, int out[NUM_USERS]);

#endif
