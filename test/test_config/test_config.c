#include <string.h>
#include <unity.h>

#include "config.h"

void setUp(void) {}
void tearDown(void) {}

static void test_crc32_known_value(void) {
    TEST_ASSERT_EQUAL_HEX32(0xCBF43926, crc32("123456789", 9));
}

static void test_roundtrip(void) {
    uint32_t users[NUM_USERS];
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = i % 3 ? USER_EMPTY : 0x716d62 + i;
    }
    config_record_t r;
    config_record_make(&r, users);
    TEST_ASSERT_TRUE(config_record_valid(&r));
    TEST_ASSERT_EQUAL_MEMORY(users, r.users, sizeof users);
}

static void test_erased_flash_is_invalid(void) {
    config_record_t r;
    memset(&r, 0xFF, sizeof r);
    TEST_ASSERT_FALSE(config_record_valid(&r));
}

static void test_corruption_detected(void) {
    uint32_t users[NUM_USERS];
    memset(users, 0xFF, sizeof users);
    config_record_t r;
    config_record_make(&r, users);
    r.users[5] ^= 0x10;
    TEST_ASSERT_FALSE(config_record_valid(&r));
    config_record_make(&r, users);
    r.version++;
    TEST_ASSERT_FALSE(config_record_valid(&r));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_crc32_known_value);
    RUN_TEST(test_roundtrip);
    RUN_TEST(test_erased_flash_is_invalid);
    RUN_TEST(test_corruption_detected);
    return UNITY_END();
}
