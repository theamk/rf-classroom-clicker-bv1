#include <unity.h>

#include "buttons.h"

static button_t b;
static uint32_t now;

// Holds the raw level for `ms` milliseconds, returning OR of all events.
static unsigned hold(bool level, uint32_t ms) {
    unsigned events = 0;
    for (uint32_t i = 0; i < ms; i++) {
        events |= button_update(&b, level, now++);
    }
    return events;
}

void setUp(void) {
    now = 1000;
    button_init(&b, false, now);
}

void tearDown(void) {}

static void test_short_press(void) {
    TEST_ASSERT_EQUAL_HEX(BUTTON_PRESS, hold(true, 200));
    TEST_ASSERT_TRUE(b.pressed);
    TEST_ASSERT_EQUAL_HEX(BUTTON_RELEASE | BUTTON_SHORT, hold(false, 100));
    TEST_ASSERT_FALSE(b.pressed);
}

static void test_long_press_fires_while_held(void) {
    TEST_ASSERT_EQUAL_HEX(BUTTON_PRESS, hold(true, BUTTON_DEBOUNCE_MS + BUTTON_LONG_MS - 1));
    TEST_ASSERT_EQUAL_HEX(BUTTON_LONG, hold(true, 2));
    TEST_ASSERT_EQUAL_HEX(0, hold(true, 2000));                 // only once
    TEST_ASSERT_EQUAL_HEX(BUTTON_RELEASE, hold(false, 100));  // no SHORT
}

static void test_bounce_is_filtered(void) {
    unsigned events = 0;
    for (int i = 0; i < 10; i++) {  // 1 ms bounces
        events |= hold(true, 1);
        events |= hold(false, 1);
    }
    TEST_ASSERT_EQUAL_HEX(0, events);
    events = 0;
    for (int i = 0; i < 5; i++) {  // contact bounce then stable press
        events |= hold(true, 2);
        events |= hold(false, 2);
    }
    events |= hold(true, 100);
    TEST_ASSERT_EQUAL_HEX(BUTTON_PRESS, events);
}

static void test_held_at_boot_is_ignored(void) {
    button_init(&b, true, now);
    TEST_ASSERT_TRUE(b.pressed);
    TEST_ASSERT_EQUAL_HEX(0, hold(true, 3000));
    TEST_ASSERT_EQUAL_HEX(BUTTON_RELEASE, hold(false, 100));
    TEST_ASSERT_EQUAL_HEX(BUTTON_PRESS, hold(true, 100));
    TEST_ASSERT_EQUAL_HEX(BUTTON_RELEASE | BUTTON_SHORT, hold(false, 100));
}

static void test_time_wraparound(void) {
    now = 0xFFFFFFF0u;
    button_init(&b, false, now);
    TEST_ASSERT_EQUAL_HEX(BUTTON_PRESS, hold(true, 100));
    TEST_ASSERT_EQUAL_HEX(BUTTON_RELEASE | BUTTON_SHORT, hold(false, 100));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_short_press);
    RUN_TEST(test_long_press_fires_while_held);
    RUN_TEST(test_bounce_is_filtered);
    RUN_TEST(test_held_at_boot_is_ignored);
    RUN_TEST(test_time_wraparound);
    return UNITY_END();
}
