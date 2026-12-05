#include <stdlib.h>
#include <unity.h>

#include "ev1527.h"

#define MAX_FRAMES 64

static ev1527_decoder_t dec;
static ev1527_frame_t frames[MAX_FRAMES];
static int nframes;

void setUp(void) {
    ev1527_init(&dec);
    nframes = 0;
}

void tearDown(void) {}

static void pulse(bool level, uint32_t us) {
    ev1527_frame_t f;
    if (ev1527_feed(&dec, level, us, &f) && nframes < MAX_FRAMES) {
        frames[nframes++] = f;
    }
}

// Send one frame; high_skew_us is added to every high and taken from every
// low, mimicking receiver pulse-width distortion.
static void send_frame(uint32_t code, uint32_t t, int high_skew_us) {
    pulse(true, t + high_skew_us);
    pulse(false, 31 * t - high_skew_us);
    for (int i = EV1527_BITS - 1; i >= 0; i--) {
        bool one = (code >> i) & 1;
        pulse(true, (one ? 3 : 1) * t + high_skew_us);
        pulse(false, (one ? 1 : 3) * t - high_skew_us);
    }
}

static void send_noise(int npulses, uint32_t max_us) {
    for (int i = 0; i < npulses; i++) {
        pulse(i % 2 == 0, 1 + (uint32_t)rand() % max_us);
    }
}

static void test_clean_frame(void) {
    send_frame(0xA5C3E1, 350, 0);
    TEST_ASSERT_EQUAL_INT(1, nframes);
    TEST_ASSERT_EQUAL_HEX32(0xA5C3E1, frames[0].code);
    TEST_ASSERT_EQUAL_UINT32(350, frames[0].t_us);
}

static void test_id_and_buttons(void) {
    TEST_ASSERT_EQUAL_HEX32(0x12345, EV1527_ID(0x123458));
    TEST_ASSERT_EQUAL_HEX32(0x8, EV1527_BUTTONS(0x123458));
}

static void test_range_of_periods(void) {
    const uint32_t periods[] = {120, 250, 320, 450, 600, 900};
    for (unsigned i = 0; i < sizeof periods / sizeof periods[0]; i++) {
        setUp();
        send_frame(0x0F0F0F, periods[i], 0);
        TEST_ASSERT_EQUAL_INT_MESSAGE(1, nframes, "frame not decoded");
        TEST_ASSERT_EQUAL_HEX32(0x0F0F0F, frames[0].code);
        TEST_ASSERT_EQUAL_UINT32(periods[i], frames[0].t_us);
    }
}

static void test_pulse_width_distortion(void) {
    send_frame(0x00FFFF, 300, 120);
    send_frame(0xFFFF00, 300, -120);
    TEST_ASSERT_EQUAL_INT(2, nframes);
    TEST_ASSERT_EQUAL_HEX32(0x00FFFF, frames[0].code);
    TEST_ASSERT_EQUAL_HEX32(0xFFFF00, frames[1].code);
}

static void test_noise_then_repeated_frames(void) {
    srand(1);
    send_noise(1001, 2000);
    for (int i = 0; i < 5; i++) {
        send_frame(0x123458, 330, 0);
    }
    send_noise(1000, 2000);
    TEST_ASSERT_EQUAL_INT(5, nframes);
    for (int i = 0; i < nframes; i++) {
        TEST_ASSERT_EQUAL_HEX32(0x123458, frames[i].code);
    }
}

static void test_glitch_rejects_frame(void) {
    pulse(true, 300);
    pulse(false, 31 * 300);
    for (int i = 0; i < 10; i++) {
        pulse(true, 300);
        pulse(false, 900);
    }
    pulse(true, 300);
    pulse(false, 400);  // bit split by a glitch
    pulse(true, 60);
    pulse(false, 440);
    for (int i = 0; i < 13; i++) {
        pulse(true, 300);
        pulse(false, 900);
    }
    TEST_ASSERT_EQUAL_INT(0, nframes);
}

static void test_truncated_frame_then_full_frame(void) {
    pulse(true, 300);
    pulse(false, 31 * 300);
    for (int i = 0; i < 12; i++) {
        pulse(true, 900);
        pulse(false, 300);
    }
    send_frame(0x00000F, 300, 0);
    TEST_ASSERT_EQUAL_INT(1, nframes);
    TEST_ASSERT_EQUAL_HEX32(0x00000F, frames[0].code);
}

static void test_noise_rarely_forms_frames(void) {
    // Pure noise should essentially never pass the timing checks.
    srand(2);
    send_noise(2000000, 3000);
    TEST_ASSERT_LESS_OR_EQUAL_INT(2, nframes);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_clean_frame);
    RUN_TEST(test_id_and_buttons);
    RUN_TEST(test_range_of_periods);
    RUN_TEST(test_pulse_width_distortion);
    RUN_TEST(test_noise_then_repeated_frames);
    RUN_TEST(test_glitch_rejects_frame);
    RUN_TEST(test_truncated_frame_then_full_frame);
    RUN_TEST(test_noise_rarely_forms_frames);
    return UNITY_END();
}
