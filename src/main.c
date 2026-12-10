// RF classroom clicker teacher station. See README.md for the design.
//
// Modes:
//   normal  answers are listed on the TFT; "Clear all" restarts the question,
//           "Clear first" removes the earliest answer, "Setup" enters setup
//   setup   assign remotes to users: "Clear all"/"Clear first" select the
//           previous/next user, "Blink LEDs" assigns the last received code
//           to the selected user, "Setup" saves (if changed) and exits
//
// LEDs: one light per user on each strip (see led_frame.h). In normal mode,
// "Blink LEDs" shows random colors while held; held for a second, the lights
// run off from the center. When the blink finishes (button released, or
// run-off done), it acts as "Clear all".
//
// POWER switch: it disconnects the battery; its output is sensed by the ADC
// (see battery_logic.h). Without USB, switching off removes all power. With
// USB plugged in, the Pico keeps running, so the station pretends to be off:
// the TFT and its backlight are off, LEDs are dark (they are unpowered
// anyway), and buttons and remotes are ignored. Turning it back on starts
// fresh in normal mode (unsaved setup changes are discarded, answers
// cleared). The title bar shows the battery level, and the status line warns
// when it is low.
//
// Buttons can also be simulated over USB serial:
//   c  Clear all     f  Clear first     s  Setup (short)     l  Setup (long)
//   b  Blink LEDs: press, or release if pressed     B  Blink LEDs held 1 s, released
//   t  LED wiring test: users 1-16 lit in turn, then all red, green, blue, white
//   p  toggle power (until the POWER switch next changes)
//
// Besides radio logs (see radio.h), events are logged over USB serial:
//   ANSWER user=05 answer=B t=12.3s
//   IGNORED unknown remote id=0x716d6 / IGNORED user=05 btn=0x6
//   CLEAR all / CLEAR first user=05
//   MODE setup / MODE normal / MASK on / MASK off / POWER on / POWER off
//   BATTERY 3.85V 62% usb=1 (every 10 s)
//   SETUP <result> / CONFIG <status> / BLINK start / BLINK runoff / BLINK done
//   LEDTEST start / LEDTEST done

#include <inttypes.h>
#include <stdio.h>

#include "answers.h"
#include "answers_screen.h"
#include "battery.h"
#include "battery_logic.h"
#include "buttons.h"
#include "config_flash.h"
#include "ev1527.h"
#include "ili9341.h"
#include "led_frame.h"
#include "leds.h"
#include "pico/stdio_usb.h"
#include "pico/stdlib.h"
#include "pins.h"
#include "radio.h"
#include "screen.h"
#include "setup.h"
#include "setup_screen.h"

#define RENDER_INTERVAL_US 20000u
#define MESSAGE_US 3000000u

typedef enum { MODE_NORMAL, MODE_SETUP } app_mode_t;

typedef enum { BTN_MASK, BTN_CLEAR_ALL, BTN_CLEAR_FIRST, BTN_SETUP, BTN_BLINK, NUM_BUTTONS } button_id_t;

static const uint button_pins[NUM_BUTTONS] = {
    [BTN_MASK] = PIN_BTN_MASK_ANSWERS,
    [BTN_CLEAR_ALL] = PIN_BTN_CLEAR_ALL,
    [BTN_CLEAR_FIRST] = PIN_BTN_CLEAR_FIRST,
    [BTN_SETUP] = PIN_BTN_SETUP,
    [BTN_BLINK] = PIN_BTN_BLINK_LEDS,
};

static app_mode_t mode = MODE_NORMAL;
static uint32_t users[NUM_USERS];  // saved assignment, used in normal mode
static setup_state_t setup;        // working copy while in setup mode
static answers_t answers;
static bool mask;
static bool power_on = true;
static battery_t battery;
static bool led_test_active;
static blink_t blink;
static bool blink_key_held;  // serial simulation of holding "Blink LEDs"
static uint64_t led_test_start_us;
static button_t buttons[NUM_BUTTONS];

static const uint32_t *current_users(void) {
    return mode == MODE_SETUP ? setup.users : users;
}

static void message(const char *text) {
    printf("%s\n", text);
    screen_message(text, time_us_64(), MESSAGE_US);
}

static void on_press(uint32_t code, uint64_t first_frame_us) {
    if (!power_on) {
        return;
    }
    if (mode == MODE_SETUP) {
        setup_on_press(&setup, code);
    }
    int user;
    char text[48];
    switch (answers_on_press(&answers, current_users(), code, first_frame_us, &user)) {
    case PRESS_ACCEPTED: {
        const user_answer_t *u = &answers.users[user];
        uint32_t tenths = (uint32_t)(u->elapsed_us / 100000);
        printf("ANSWER user=%02d answer=%c t=%" PRIu32 ".%" PRIu32 "s\n", user + 1, 'A' + u->answer, tenths / 10,
               tenths % 10);
        return;
    }
    case PRESS_UNKNOWN_REMOTE:
        printf("IGNORED unknown remote id=0x%05" PRIx32 "\n", EV1527_ID(code));
        snprintf(text, sizeof text, "Unknown remote %05" PRIX32, EV1527_ID(code));
        break;
    case PRESS_BAD_BUTTON:
    default:
        printf("IGNORED user=%02d btn=0x%" PRIx32 "\n", user + 1, EV1527_BUTTONS(code));
        snprintf(text, sizeof text, "%02d: ignored btn %" PRIX32, user + 1, EV1527_BUTTONS(code));
        break;
    }
    answers_screen_status(text, COLOR_GRAY);
}

static void enter_setup(void) {
    setup_init(&setup, users);
    mode = MODE_SETUP;
    screen_reset(SETUP_SCREEN_FONT);
    printf("MODE setup\n");
}

static void exit_setup(void) {
    if (setup.changed) {
        for (int i = 0; i < NUM_USERS; i++) {
            users[i] = setup.users[i];
        }
        message(config_save(users) ? "CONFIG saved" : "CONFIG SAVE FAILED");
    }
    mode = MODE_NORMAL;
    answers_clear_all(&answers, time_us_64());
    answers_screen_status("", COLOR_GRAY);
    screen_reset(ANSWERS_SCREEN_FONT);
    printf("MODE normal\n");
}

static void teach(void) {
    char text[48];
    int moved_from;
    switch (setup_teach(&setup, &moved_from)) {
    case TEACH_NO_CODE:
        snprintf(text, sizeof text, "No code received");
        break;
    case TEACH_NOT_RED:
        snprintf(text, sizeof text, "Not a RED button");
        break;
    default:
        if (moved_from >= 0) {
            snprintf(text, sizeof text, "Moved %02d -> %02d", moved_from + 1, setup.selected + 1);
        } else {
            snprintf(text, sizeof text, "Taught user %02d", setup.selected + 1);
        }
        break;
    }
    printf("SETUP ");
    message(text);
}

static void set_power(bool on) {
    if (on == power_on) {
        return;
    }
    power_on = on;
    if (on) {
        ili9341_set_power(true);
        mode = MODE_NORMAL;
        answers_clear_all(&answers, time_us_64());
        answers_screen_status("", COLOR_GRAY);
        screen_reset(ANSWERS_SCREEN_FONT);
    } else {
        led_test_active = false;
        blink_cancel(&blink);
        blink_key_held = false;
        leds_off();
        gpio_put(PICO_DEFAULT_LED_PIN, 0);
        ili9341_set_power(false);
    }
    printf("POWER %s\n", on ? "on" : "off");
}

static void clear_all(void) {
    answers_clear_all(&answers, time_us_64());
    answers_screen_status("", COLOR_GRAY);
    printf("CLEAR all\n");
}

static uint32_t now_ms(void) {
    return to_ms_since_boot(get_absolute_time());
}

static void blink_done(void) {
    printf("BLINK done\n");
    if (mode == MODE_NORMAL) {
        clear_all();
    }
}

static void start_led_test(void) {
    led_test_active = true;
    led_test_start_us = time_us_64();
    screen_message("LED test", led_test_start_us, LED_TEST_MS * 1000u);
    printf("LEDTEST start\n");
}

static void update_leds(uint64_t now) {
    rgb_t student[NUM_USERS], teacher[NUM_USERS];
    if (blink.active) {
        if (blink_frame(&blink, now_ms(), student, teacher)) {
            leds_show(student, teacher);
            return;
        }
        blink_done();  // run-off finished
    }
    if (led_test_active && !led_frame_test((uint32_t)((now - led_test_start_us) / 1000), student, teacher)) {
        led_test_active = false;
        printf("LEDTEST done\n");
    }
    if (!led_test_active) {
        led_frame_answers(&answers, mask, student, teacher);
    }
    leds_show(student, teacher);
}

static void handle_blink_button(unsigned events) {
    // a release always ends a held blink, even if the mode changed meanwhile
    if ((events & BUTTON_RELEASE) && blink.active && !blink.running_off) {
        blink_release(&blink);
        blink_done();
    }
    if (mode == MODE_SETUP) {
        if (events & BUTTON_PRESS) {
            teach();
        }
        return;
    }
    if (events & BUTTON_PRESS) {
        led_test_active = false;
        blink_start(&blink, time_us_32());
        printf("BLINK start\n");
    }
    if ((events & BUTTON_LONG) && blink.active && !blink.running_off) {
        blink_long(&blink, now_ms());
        printf("BLINK runoff\n");
    }
}

static void handle_button(button_id_t id, unsigned events) {
    if (!power_on) {
        return;
    }
    if (id == BTN_BLINK) {
        handle_blink_button(events);
        return;
    }
    if (id == BTN_MASK) {
        if (events & (BUTTON_PRESS | BUTTON_RELEASE)) {
            mask = buttons[BTN_MASK].pressed;
            printf("MASK %s\n", mask ? "on" : "off");
        }
        return;
    }
    if (mode == MODE_NORMAL) {
        if (id == BTN_CLEAR_ALL && (events & BUTTON_PRESS)) {
            clear_all();
        } else if (id == BTN_CLEAR_FIRST && (events & BUTTON_PRESS)) {
            int user = answers_clear_first(&answers);
            if (user >= 0) {
                printf("CLEAR first user=%02d\n", user + 1);
            }
        } else if (id == BTN_SETUP && (events & (BUTTON_SHORT | BUTTON_LONG))) {
            enter_setup();
        }
    } else {
        if (id == BTN_CLEAR_ALL && (events & BUTTON_PRESS)) {
            setup_select_prev(&setup);
        } else if (id == BTN_CLEAR_FIRST && (events & BUTTON_PRESS)) {
            setup_select_next(&setup);
        } else if (id == BTN_SETUP && (events & (BUTTON_SHORT | BUTTON_LONG))) {
            exit_setup();
        }
    }
}

static bool button_raw(button_id_t id) {
    return !gpio_get(button_pins[id]);  // active low
}

static void buttons_init(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        gpio_init(button_pins[i]);
        gpio_set_dir(button_pins[i], GPIO_IN);
        gpio_pull_up(button_pins[i]);
    }
    sleep_us(100);  // let pull-ups settle
    uint32_t now_ms = to_ms_since_boot(get_absolute_time());
    for (int i = 0; i < NUM_BUTTONS; i++) {
        button_init(&buttons[i], button_raw(i), now_ms);
    }
    mask = buttons[BTN_MASK].pressed;
}

static void buttons_poll(void) {
    uint32_t now_ms = to_ms_since_boot(get_absolute_time());
    for (int i = 0; i < NUM_BUTTONS; i++) {
        unsigned events = button_update(&buttons[i], button_raw(i), now_ms);
        if (events) {
            handle_button(i, events);
        }
    }
}

static void serial_poll(void) {
    switch (getchar_timeout_us(0)) {
    case 'c': handle_button(BTN_CLEAR_ALL, BUTTON_PRESS); break;
    case 'f': handle_button(BTN_CLEAR_FIRST, BUTTON_PRESS); break;
    case 's': handle_button(BTN_SETUP, BUTTON_SHORT); break;
    case 'l': handle_button(BTN_SETUP, BUTTON_LONG); break;
    case 'b':
        blink_key_held = !blink_key_held;
        handle_button(BTN_BLINK, blink_key_held ? BUTTON_PRESS : BUTTON_RELEASE);
        break;
    case 'B':  // press, hold for a second, release (the run-off continues)
        if (!blink_key_held) {
            handle_button(BTN_BLINK, BUTTON_PRESS);
        }
        handle_button(BTN_BLINK, BUTTON_LONG);
        handle_button(BTN_BLINK, BUTTON_RELEASE);
        blink_key_held = false;
        break;
    case 't':
        if (power_on) {
            blink_cancel(&blink);
            start_led_test();
        }
        break;
    case 'p': set_power(!power_on); break;
    default: break;
    }
}

static int count_users(void) {
    int n = 0;
    for (int i = 0; i < NUM_USERS; i++) {
        n += users[i] != USER_EMPTY;
    }
    return n;
}

#define BATTERY_LOG_US 10000000u

static void battery_poll(uint64_t now) {
    static uint64_t last_log_us;
    if (battery_update(&battery, battery_hw_read_mv())) {
        set_power(battery.on);
    }
    if (BATTERY_SENSE && now - last_log_us >= BATTERY_LOG_US) {
        battery_info_t info;
        battery_info(&battery, battery_hw_usb_present(), &info);
        printf("BATTERY %lu.%02luV %d%% usb=%d\n", (unsigned long)(info.mv / 1000),
               (unsigned long)(info.mv % 1000 / 10), info.percent, info.usb);
        last_log_us = now;
    }
}

int main(void) {
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    bool loaded = config_load(users);
    answers_clear_all(&answers, time_us_64());
    buttons_init();
    battery_hw_init();
    battery_init(&battery, battery_hw_read_mv());
    radio_init(on_press);
    leds_init();
    ili9341_init();
    screen_reset(ANSWERS_SCREEN_FONT);
    if (!battery.on) {
        set_power(false);
    }

    bool was_connected = false;
    uint64_t last_render_us = 0;
    while (true) {
        bool connected = stdio_usb_connected();
        if (connected && !was_connected) {
            printf("READY clicker, %s mode, power %s, keys: c f s l b B t p\n", mode == MODE_SETUP ? "setup" : "normal",
                   power_on ? "on" : "off");
            printf("CONFIG %s, %d remotes\n", loaded ? "loaded" : "empty", count_users());
        }
        was_connected = connected;

        radio_poll();
        battery_poll(time_us_64());
        buttons_poll();
        serial_poll();
        if (!power_on) {
            sleep_ms(1);
            continue;
        }
        gpio_put(PICO_DEFAULT_LED_PIN, radio_any_held());

        uint64_t now = time_us_64();
        if (now - last_render_us >= RENDER_INTERVAL_US) {
            if (mode == MODE_SETUP) {
                setup_screen_render(&setup, now);
            } else {
                battery_info_t info;
                battery_info(&battery, battery_hw_usb_present(), &info);
                answers_screen_render(&answers, users, mask, BATTERY_SENSE ? &info : NULL, now);
            }
            update_leds(now);
            last_render_us = now;
        }
        sleep_ms(1);
    }
}
