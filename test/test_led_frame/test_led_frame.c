#include <unity.h>

#include "led_frame.h"

static uint32_t users[NUM_USERS];
static answers_t a;
static rgb_t student[NUM_USERS], teacher[NUM_USERS];

#define CODE(id, btn) (((uint32_t)(id) << 4) | (btn))

void setUp(void) {
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    users[0] = CODE(0x11111, 2);   // type 1: A=2, B=4, C=1
    users[5] = CODE(0x22222, 4);   // type 2: A=4, B=2
    users[15] = CODE(0x33333, 8);  // type 3: A=8, B=4, C=2
    answers_clear_all(&a, 0);
}

void tearDown(void) {}

static void assert_rgb(uint8_t r, uint8_t g, uint8_t b, rgb_t c) {
    TEST_ASSERT_EQUAL_UINT8(r, c.r);
    TEST_ASSERT_EQUAL_UINT8(g, c.g);
    TEST_ASSERT_EQUAL_UINT8(b, c.b);
}

static void press(uint32_t code) {
    int user;
    answers_on_press(&a, users, code, 1000, &user);
}

static void test_no_answers_all_dark(void) {
    led_frame_answers(&a, false, student, teacher);
    TEST_ASSERT_EQUAL_UINT32(0, led_current_ma(student, NUM_USERS));
    TEST_ASSERT_EQUAL_UINT32(0, led_current_ma(teacher, NUM_USERS));
}

static void test_answer_colors(void) {
    press(CODE(0x11111, 2));  // user 0: A red
    press(CODE(0x22222, 2));  // user 5: B green
    press(CODE(0x33333, 2));  // user 15: C blue
    led_frame_answers(&a, false, student, teacher);
    assert_rgb(LED_LEVEL_STUDENT, 0, 0, student[0]);
    assert_rgb(0, LED_LEVEL_STUDENT, 0, student[5]);
    assert_rgb(0, 0, LED_LEVEL_STUDENT, student[15]);
    assert_rgb(LED_LEVEL_TEACHER, 0, 0, teacher[0]);
    assert_rgb(0, LED_LEVEL_TEACHER, 0, teacher[5]);
    assert_rgb(0, 0, LED_LEVEL_TEACHER, teacher[15]);
    assert_rgb(0, 0, 0, student[1]);
    assert_rgb(0, 0, 0, teacher[1]);
}

static void test_mask_whites_student_only(void) {
    press(CODE(0x22222, 2));
    led_frame_answers(&a, true, student, teacher);
    assert_rgb(LED_LEVEL_STUDENT, LED_LEVEL_STUDENT, LED_LEVEL_STUDENT, student[5]);
    assert_rgb(0, LED_LEVEL_TEACHER, 0, teacher[5]);
}

static void test_led_test_sequence(void) {
    TEST_ASSERT_TRUE(led_frame_test(0, student, teacher));
    TEST_ASSERT_TRUE(student[0].r > 0 && student[0].g > 0 && student[0].b > 0);
    TEST_ASSERT_TRUE(teacher[0].r > 0);
    assert_rgb(0, 0, 0, student[1]);

    TEST_ASSERT_TRUE(led_frame_test(7 * LED_TEST_STEP_MS + 50, student, teacher));
    assert_rgb(0, 0, 0, student[6]);
    TEST_ASSERT_TRUE(student[7].r > 0);
    assert_rgb(0, 0, 0, teacher[8]);

    uint32_t colors_start = NUM_USERS * LED_TEST_STEP_MS;
    TEST_ASSERT_TRUE(led_frame_test(colors_start, student, teacher));
    assert_rgb(LED_LEVEL_STUDENT, 0, 0, student[3]);
    TEST_ASSERT_TRUE(led_frame_test(colors_start + LED_TEST_COLOR_MS, student, teacher));
    assert_rgb(0, LED_LEVEL_STUDENT, 0, student[3]);
    TEST_ASSERT_TRUE(led_frame_test(colors_start + 2 * LED_TEST_COLOR_MS, student, teacher));
    assert_rgb(0, 0, LED_LEVEL_TEACHER, teacher[12]);
    TEST_ASSERT_TRUE(led_frame_test(LED_TEST_MS - 1, student, teacher));
    assert_rgb(LED_LEVEL_STUDENT, LED_LEVEL_STUDENT, LED_LEVEL_STUDENT, student[15]);

    TEST_ASSERT_FALSE(led_frame_test(LED_TEST_MS, student, teacher));
    TEST_ASSERT_EQUAL_UINT32(0, led_current_ma(student, NUM_USERS));
}

static void test_current_estimate(void) {
    rgb_t leds[2] = {{255, 0, 0}, {255, 255, 255}};
    TEST_ASSERT_EQUAL_UINT32(4 * LED_MA_PER_CHANNEL, led_current_ma(leds, 2));
}

static void test_current_limit(void) {
    rgb_t leds[32];
    for (int i = 0; i < 32; i++) {
        leds[i] = (rgb_t){200, 200, 200};
    }
    TEST_ASSERT_TRUE(led_current_ma(leds, 32) > LED_CURRENT_BUDGET_MA);
    led_limit_current(leds, 32, LED_CURRENT_BUDGET_MA);
    uint32_t ma = led_current_ma(leds, 32);
    TEST_ASSERT_TRUE(ma <= LED_CURRENT_BUDGET_MA);
    TEST_ASSERT_TRUE(ma >= LED_CURRENT_BUDGET_MA - 10);  // not dimmed more than needed
    TEST_ASSERT_EQUAL_UINT8(leds[0].r, leds[31].b);   // evenly
}

static void test_current_limit_leaves_small_frames(void) {
    rgb_t leds[3] = {{160, 0, 0}, {0, 80, 0}, {0, 0, 255}};
    led_limit_current(leds, 3, LED_CURRENT_BUDGET_MA);
    assert_rgb(160, 0, 0, leds[0]);
    assert_rgb(0, 80, 0, leds[1]);
    assert_rgb(0, 0, 255, leds[2]);
}

static void test_all_answered_colors_fit_budget_almost(void) {
    // typical worst case: everyone answered (single color each)
    for (int i = 0; i < NUM_USERS; i++) {
        a.users[i].answered = true;
        a.users[i].answer = ANSWER_A;
    }
    led_frame_answers(&a, false, student, teacher);
    uint32_t ma = led_current_ma(student, NUM_USERS) + led_current_ma(teacher, NUM_USERS);
    TEST_ASSERT_TRUE(ma <= LED_CURRENT_BUDGET_MA + 5);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_no_answers_all_dark);
    RUN_TEST(test_answer_colors);
    RUN_TEST(test_mask_whites_student_only);
    RUN_TEST(test_led_test_sequence);
    RUN_TEST(test_current_estimate);
    RUN_TEST(test_current_limit);
    RUN_TEST(test_current_limit_leaves_small_frames);
    RUN_TEST(test_all_answered_colors_fit_budget_almost);
    return UNITY_END();
}
