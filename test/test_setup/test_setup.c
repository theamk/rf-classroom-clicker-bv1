#include <unity.h>

#include "remotes.h"
#include "setup.h"

static setup_state_t s;

void setUp(void) {
    uint32_t users[NUM_USERS];
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    setup_init(&s, users);
}

void tearDown(void) {}

static void test_remote_types(void) {
    TEST_ASSERT_EQUAL(REMOTE_T1, remote_type_from_red(2));
    TEST_ASSERT_EQUAL(REMOTE_T2, remote_type_from_red(4));
    TEST_ASSERT_EQUAL(REMOTE_T3, remote_type_from_red(8));
    TEST_ASSERT_EQUAL(REMOTE_UNKNOWN, remote_type_from_red(1));
    TEST_ASSERT_EQUAL(REMOTE_UNKNOWN, remote_type_from_red(6));
    TEST_ASSERT_EQUAL(REMOTE_UNKNOWN, remote_type_from_red(0));
}

static void test_remote_answers(void) {
    TEST_ASSERT_EQUAL(ANSWER_A, remote_answer(REMOTE_T1, 2));
    TEST_ASSERT_EQUAL(ANSWER_B, remote_answer(REMOTE_T1, 4));
    TEST_ASSERT_EQUAL(ANSWER_C, remote_answer(REMOTE_T1, 1));
    TEST_ASSERT_EQUAL(ANSWER_A, remote_answer(REMOTE_T2, 4));
    TEST_ASSERT_EQUAL(ANSWER_B, remote_answer(REMOTE_T2, 2));
    TEST_ASSERT_EQUAL(ANSWER_NONE, remote_answer(REMOTE_T2, 1));
    TEST_ASSERT_EQUAL(ANSWER_A, remote_answer(REMOTE_T3, 8));
    TEST_ASSERT_EQUAL(ANSWER_B, remote_answer(REMOTE_T3, 4));
    TEST_ASSERT_EQUAL(ANSWER_C, remote_answer(REMOTE_T3, 2));
    TEST_ASSERT_EQUAL(ANSWER_NONE, remote_answer(REMOTE_T3, 1));  // D ignored
    TEST_ASSERT_EQUAL(ANSWER_NONE, remote_answer(REMOTE_T1, 6));  // two buttons
    TEST_ASSERT_EQUAL(ANSWER_NONE, remote_answer(REMOTE_T1, 0));
    TEST_ASSERT_EQUAL(ANSWER_NONE, remote_answer(REMOTE_UNKNOWN, 2));
}

static void test_selection_wraps(void) {
    setup_select_prev(&s);
    TEST_ASSERT_EQUAL_INT(NUM_USERS - 1, s.selected);
    setup_select_next(&s);
    setup_select_next(&s);
    TEST_ASSERT_EQUAL_INT(1, s.selected);
}

static void test_teach(void) {
    int moved;
    TEST_ASSERT_EQUAL(TEACH_NO_CODE, setup_teach(&s, &moved));
    setup_on_press(&s, 0x716d66);  // two buttons
    TEST_ASSERT_EQUAL(TEACH_NOT_RED, setup_teach(&s, &moved));
    TEST_ASSERT_FALSE(s.changed);

    setup_select_next(&s);
    setup_on_press(&s, 0x716d62);
    TEST_ASSERT_EQUAL(TEACH_OK, setup_teach(&s, &moved));
    TEST_ASSERT_EQUAL_INT(-1, moved);
    TEST_ASSERT_EQUAL_HEX32(0x716d62, s.users[1]);
    TEST_ASSERT_TRUE(s.changed);
    TEST_ASSERT_EQUAL_INT(1, users_find_id(s.users, 0x716d6));
    TEST_ASSERT_EQUAL_INT(-1, users_find_id(s.users, 0x12345));
}

static void test_teach_moves_remote(void) {
    int moved;
    setup_on_press(&s, 0x716d62);
    setup_teach(&s, &moved);
    setup_select_next(&s);
    setup_select_next(&s);
    setup_on_press(&s, 0x716d62);
    TEST_ASSERT_EQUAL(TEACH_OK, setup_teach(&s, &moved));
    TEST_ASSERT_EQUAL_INT(0, moved);
    TEST_ASSERT_EQUAL_HEX32(USER_EMPTY, s.users[0]);
    TEST_ASSERT_EQUAL_HEX32(0x716d62, s.users[2]);
}

static void test_reteach_same_is_not_a_change(void) {
    int moved;
    uint32_t users[NUM_USERS];
    for (int i = 0; i < NUM_USERS; i++) {
        users[i] = USER_EMPTY;
    }
    users[0] = 0x716d62;
    setup_init(&s, users);
    setup_on_press(&s, 0x716d62);
    TEST_ASSERT_EQUAL(TEACH_OK, setup_teach(&s, &moved));
    TEST_ASSERT_FALSE(s.changed);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_remote_types);
    RUN_TEST(test_remote_answers);
    RUN_TEST(test_selection_wraps);
    RUN_TEST(test_teach);
    RUN_TEST(test_teach_moves_remote);
    RUN_TEST(test_reteach_same_is_not_a_change);
    return UNITY_END();
}
