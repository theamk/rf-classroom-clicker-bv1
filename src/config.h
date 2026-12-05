// Persistent configuration record. Hardware-independent; see config_flash.h
// for storage.

#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stdint.h>

#include "setup.h"

#define CONFIG_MAGIC 0x314B4C43u  // "CLK1"
#define CONFIG_VERSION 1

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t users[NUM_USERS];
    uint32_t crc;  // CRC-32 of all preceding fields
} config_record_t;

void config_record_make(config_record_t *r, const uint32_t users[NUM_USERS]);
bool config_record_valid(const config_record_t *r);

uint32_t crc32(const void *data, uint32_t len);

#endif
