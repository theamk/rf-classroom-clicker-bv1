#include "config.h"

#include <stddef.h>
#include <string.h>

uint32_t crc32(const void *data, uint32_t len) {
    const uint8_t *p = data;
    uint32_t crc = 0xFFFFFFFFu;
    while (len--) {
        crc ^= *p++;
        for (int i = 0; i < 8; i++) {
            crc = (crc >> 1) ^ (0xEDB88320u & -(crc & 1));
        }
    }
    return ~crc;
}

void config_record_make(config_record_t *r, const uint32_t users[NUM_USERS]) {
    memset(r, 0, sizeof *r);
    r->magic = CONFIG_MAGIC;
    r->version = CONFIG_VERSION;
    memcpy(r->users, users, sizeof r->users);
    r->crc = crc32(r, offsetof(config_record_t, crc));
}

bool config_record_valid(const config_record_t *r) {
    return r->magic == CONFIG_MAGIC && r->version == CONFIG_VERSION &&
           r->crc == crc32(r, offsetof(config_record_t, crc));
}
