// Setup mode logic: assigning remotes to users. Hardware-independent.
//
// Each user slot stores the full code sent by the remote's RED button
// (20-bit ID + button bits); the button bits identify the remote type.

#ifndef SETUP_H
#define SETUP_H

#include <stdbool.h>
#include <stdint.h>

#define NUM_USERS 16
#define USER_EMPTY 0xFFFFFFFFu  // matches erased flash

typedef struct {
    uint32_t users[NUM_USERS];
    int selected;
    bool have_last;
    uint32_t last_code;
    bool changed;  // users[] modified since setup_init
} setup_state_t;

typedef enum {
    TEACH_OK,
    TEACH_NO_CODE,     // nothing received yet
    TEACH_NOT_RED,     // last code is not a RED button of a known remote type
} teach_result_t;

void setup_init(setup_state_t *s, const uint32_t users[NUM_USERS]);
void setup_on_press(setup_state_t *s, uint32_t code);
void setup_select_prev(setup_state_t *s);
void setup_select_next(setup_state_t *s);

// Assigns the last received code to the selected user. If that remote was
// assigned to another user, it is removed from there (returned in *moved_from,
// -1 otherwise).
teach_result_t setup_teach(setup_state_t *s, int *moved_from);

// Index of the user whose remote has this 20-bit ID, or -1.
int users_find_id(const uint32_t users[NUM_USERS], uint32_t id);

#endif
