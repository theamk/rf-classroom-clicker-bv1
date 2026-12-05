// Configuration storage in the last 4 KB sector of the Pico's flash.
// Uploading new firmware does not touch this sector, so settings survive.

#ifndef CONFIG_FLASH_H
#define CONFIG_FLASH_H

#include <stdbool.h>
#include <stdint.h>

#include "setup.h"

// Loads users; on missing or corrupt data fills USER_EMPTY and returns false.
bool config_load(uint32_t users[NUM_USERS]);

// Saves users. Blocks for ~50 ms with interrupts disabled, so radio frames
// arriving meanwhile are lost. Returns false if verification fails.
bool config_save(const uint32_t users[NUM_USERS]);

#endif
