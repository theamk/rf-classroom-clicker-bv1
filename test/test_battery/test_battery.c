#include <unity.h>

#include "battery_logic.h"

static battery_t b;

void setUp(void) {}
void tearDown(void) {}

// Feeds n readings; returns how many times the switch state changed.
static int feed(uint32_t mv, int n) {
    int changes = 0;
    for (int i = 0; i < n; i++) {
        changes += battery_update(&b, mv);
    }
    return changes;
}

static void test_initial_state(void) {
    battery_init(&b, 3900);
    TEST_ASSERT_TRUE(b.on);
    battery_init(&b, 5);
    TEST_ASSERT_FALSE(b.on);
}

static void test_switching_is_debounced(void) {
    battery_init(&b, 3900);
    TEST_ASSERT_EQUAL_INT(0, feed(0, BATTERY_DEBOUNCE_SAMPLES - 1));
    TEST_ASSERT_TRUE(b.on);
    TEST_ASSERT_EQUAL_INT(1, feed(0, 1));
    TEST_ASSERT_FALSE(b.on);
    TEST_ASSERT_EQUAL_INT(0, feed(0, 100));
    TEST_ASSERT_EQUAL_INT(1, feed(3900, BATTERY_DEBOUNCE_SAMPLES));
    TEST_ASSERT_TRUE(b.on);
}

static void test_glitches_are_ignored(void) {
    battery_init(&b, 3900);
    for (int i = 0; i < 50; i++) {
        TEST_ASSERT_EQUAL_INT(0, feed(0, 5));
        TEST_ASSERT_EQUAL_INT(0, feed(3900, 1));
    }
    TEST_ASSERT_TRUE(b.on);
}

static void test_hysteresis(void) {
    battery_init(&b, 3900);
    TEST_ASSERT_EQUAL_INT(0, feed(1700, 100));  // between thresholds: stays on
    TEST_ASSERT_TRUE(b.on);
    battery_init(&b, 0);
    TEST_ASSERT_EQUAL_INT(0, feed(1700, 100));  // ...and stays off
    TEST_ASSERT_FALSE(b.on);
}

static void test_smoothing(void) {
    battery_info_t info;
    battery_init(&b, 3800);
    feed(3900, 2000);  // settles
    battery_info(&b, false, &info);
    TEST_ASSERT_INT_WITHIN(5, 3900, info.mv);
    feed(3600, 1);  // a single sag barely moves it
    battery_info(&b, false, &info);
    TEST_ASSERT_INT_WITHIN(10, 3900, info.mv);
}

static void test_percent(void) {
    TEST_ASSERT_EQUAL_INT(0, battery_percent(3000));
    TEST_ASSERT_EQUAL_INT(0, battery_percent(3300));
    TEST_ASSERT_EQUAL_INT(55, battery_percent(3800));
    TEST_ASSERT_EQUAL_INT(62, battery_percent(3850));
    TEST_ASSERT_EQUAL_INT(100, battery_percent(4200));
    TEST_ASSERT_EQUAL_INT(100, battery_percent(4300));
    int prev = 0;
    for (uint32_t mv = 3000; mv <= 4300; mv += 10) {
        int p = battery_percent(mv);
        TEST_ASSERT_TRUE(p >= prev);
        prev = p;
    }
}

static void test_warnings(void) {
    battery_info_t info;
    battery_init(&b, 3800);
    battery_info(&b, false, &info);
    TEST_ASSERT_FALSE(info.low);
    TEST_ASSERT_FALSE(info.critical);

    battery_init(&b, 3400);
    battery_info(&b, false, &info);
    TEST_ASSERT_TRUE(info.low);
    TEST_ASSERT_FALSE(info.critical);

    battery_init(&b, 3200);
    battery_info(&b, false, &info);
    TEST_ASSERT_TRUE(info.low);
    TEST_ASSERT_TRUE(info.critical);

    battery_info(&b, true, &info);  // charging: no warnings
    TEST_ASSERT_TRUE(info.usb);
    TEST_ASSERT_FALSE(info.low);
    TEST_ASSERT_FALSE(info.critical);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_initial_state);
    RUN_TEST(test_switching_is_debounced);
    RUN_TEST(test_glitches_are_ignored);
    RUN_TEST(test_hysteresis);
    RUN_TEST(test_smoothing);
    RUN_TEST(test_percent);
    RUN_TEST(test_warnings);
    return UNITY_END();
}
