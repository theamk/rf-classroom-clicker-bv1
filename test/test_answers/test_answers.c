#include <unity.h>

#include "answers.h"

static uint32_t users[NUM_USERS];
static answers_t a;

#define T1_ID 0x11111  // type 1: A=2, B=4, C=1
#define T2_ID 0x22222  // type 2: A=4, B=2
#define T3_ID 0x33333  // type 3: A=8, B=4, C=2
#define CODE(id, btn) (((uint32_t)(id) << 4) | (btn))
#define SEC 1000000ull

void setUp(void) {
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    users[0] = CODE(T1_ID, 2);
    users[3] = CODE(T2_ID, 4);
    users[7] = CODE(T3_ID, 8);
    answers_clear_all(&a, 100 * SEC);
}

void tearDown(void) {}

static press_result_t press(uint32_t code, uint64_t t, int *user) {
    return answers_on_press(&a, users, code, t, user);
}

static void test_answers_mapped_per_remote_type(void) {
    int user;
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, press(CODE(T1_ID, 4), 101 * SEC, &user));
    TEST_ASSERT_EQUAL_INT(0, user);
    TEST_ASSERT_EQUAL(ANSWER_B, a.users[0].answer);
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, press(CODE(T2_ID, 4), 102 * SEC, &user));
    TEST_ASSERT_EQUAL_INT(3, user);
    TEST_ASSERT_EQUAL(ANSWER_A, a.users[3].answer);
    TEST_ASSERT_EQUAL(PRESS_ACCEPTED, press(CODE(T3_ID, 2), 103 * SEC, &user));
    TEST_ASSERT_EQUAL(ANSWER_C, a.users[7].answer);
    TEST_ASSERT_EQUAL_UINT64(3 * SEC, a.users[7].elapsed_us);
}

static void test_ignored_presses(void) {
    int user;
    TEST_ASSERT_EQUAL(PRESS_UNKNOWN_REMOTE, press(CODE(0x44444, 2), 101 * SEC, &user));
    TEST_ASSERT_EQUAL_INT(-1, user);
    TEST_ASSERT_EQUAL(PRESS_BAD_BUTTON, press(CODE(T1_ID, 6), 101 * SEC, &user));  // two buttons
    TEST_ASSERT_EQUAL_INT(0, user);
    TEST_ASSERT_EQUAL(PRESS_BAD_BUTTON, press(CODE(T3_ID, 1), 101 * SEC, &user));  // D button
    int order[NUM_USERS];
    TEST_ASSERT_EQUAL_INT(0, answers_in_order(&a, order));
}

static void test_order_of_first_press_time_of_last(void) {
    int user, order[NUM_USERS];
    press(CODE(T3_ID, 8), 101 * SEC, &user);
    press(CODE(T1_ID, 2), 102 * SEC, &user);
    press(CODE(T2_ID, 4), 103 * SEC, &user);
    press(CODE(T3_ID, 4), 104 * SEC, &user);  // user 7 changes answer
    TEST_ASSERT_EQUAL_INT(3, answers_in_order(&a, order));
    TEST_ASSERT_EQUAL_INT(7, order[0]);
    TEST_ASSERT_EQUAL_INT(0, order[1]);
    TEST_ASSERT_EQUAL_INT(3, order[2]);
    TEST_ASSERT_EQUAL(ANSWER_B, a.users[7].answer);
    TEST_ASSERT_EQUAL_UINT64(4 * SEC, a.users[7].elapsed_us);
}

static void test_clear_first_and_rejoin(void) {
    int user, order[NUM_USERS];
    press(CODE(T3_ID, 8), 101 * SEC, &user);
    press(CODE(T1_ID, 2), 102 * SEC, &user);
    TEST_ASSERT_EQUAL_INT(7, answers_clear_first(&a));
    TEST_ASSERT_EQUAL_INT(1, answers_in_order(&a, order));
    TEST_ASSERT_EQUAL_INT(0, order[0]);
    press(CODE(T3_ID, 8), 105 * SEC, &user);  // rejoins at the end
    TEST_ASSERT_EQUAL_INT(2, answers_in_order(&a, order));
    TEST_ASSERT_EQUAL_INT(0, order[0]);
    TEST_ASSERT_EQUAL_INT(7, order[1]);
    TEST_ASSERT_EQUAL_INT(0, answers_clear_first(&a));
    TEST_ASSERT_EQUAL_INT(7, answers_clear_first(&a));
    TEST_ASSERT_EQUAL_INT(-1, answers_clear_first(&a));
}

static void test_clear_all(void) {
    int user, order[NUM_USERS];
    press(CODE(T1_ID, 2), 101 * SEC, &user);
    answers_clear_all(&a, 200 * SEC);
    TEST_ASSERT_EQUAL_INT(0, answers_in_order(&a, order));
    press(CODE(T1_ID, 2), 199 * SEC, &user);  // press began before clear
    TEST_ASSERT_EQUAL_UINT64(0, a.users[0].elapsed_us);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_answers_mapped_per_remote_type);
    RUN_TEST(test_ignored_presses);
    RUN_TEST(test_order_of_first_press_time_of_last);
    RUN_TEST(test_clear_first_and_rejoin);
    RUN_TEST(test_clear_all);
    return UNITY_END();
}
