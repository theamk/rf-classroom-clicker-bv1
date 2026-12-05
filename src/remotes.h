// Supported remote types and their button-bit to answer mapping.
// The type is identified by which bit the A/RED button sets (see README.md).

#ifndef REMOTES_H
#define REMOTES_H

#include <stdint.h>

typedef enum {
    REMOTE_UNKNOWN = 0,
    REMOTE_T1,  // small black 2 button / small white 2-3 button: A=2, B=4, C=1
    REMOTE_T2,  // large white: A=4, B=2
    REMOTE_T3,  // stick-type: A=8, B=4, C=2, D=1 (ignored)
} remote_type_t;

typedef enum {
    ANSWER_NONE = -1,
    ANSWER_A = 0,  // RED
    ANSWER_B,      // GREEN
    ANSWER_C,      // BLUE
} answer_t;

// Type of a remote given the button bits sent by its RED button.
remote_type_t remote_type_from_red(uint32_t buttons);

// Answer for the given button bits; ANSWER_NONE for unmapped buttons or
// several buttons pressed at once.
answer_t remote_answer(remote_type_t type, uint32_t buttons);

// Two-character name: "T1".."T3", "??" for unknown.
const char *remote_type_name(remote_type_t type);

#endif
