#include "config_flash.h"

#include <string.h>

#include "config.h"
#include "hardware/flash.h"
#include "pico/flash.h"

#define CONFIG_FLASH_OFFSET (PICO_FLASH_SIZE_BYTES - FLASH_SECTOR_SIZE)

static const config_record_t *stored(void) {
    return (const config_record_t *)(XIP_BASE + CONFIG_FLASH_OFFSET);
}

bool config_load(uint32_t users[NUM_USERS]) {
    const config_record_t *r = stored();
    if (config_record_valid(r)) {
        memcpy(users, r->users, sizeof r->users);
        return true;
    }
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    return false;
}

static uint8_t page[FLASH_PAGE_SIZE];
_Static_assert(sizeof(config_record_t) <= FLASH_PAGE_SIZE, "config record must fit in one page");

static void write_page(void *param) {
    (void)param;
    flash_range_erase(CONFIG_FLASH_OFFSET, FLASH_SECTOR_SIZE);
    flash_range_program(CONFIG_FLASH_OFFSET, page, FLASH_PAGE_SIZE);
}

bool config_save(const uint32_t users[NUM_USERS]) {
    config_record_t r;
    config_record_make(&r, users);
    memset(page, 0xFF, sizeof page);
    memcpy(page, &r, sizeof r);
    if (flash_safe_execute(write_page, NULL, 100) != PICO_OK) {
        return false;
    }
    return memcmp(stored(), &r, sizeof r) == 0;
}
