#include <stdio.h>

#include "pico/stdlib.h"

int main(void) {
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    uint32_t counter = 0;
    while (true) {
        gpio_put(PICO_DEFAULT_LED_PIN, counter & 1);
        printf("rf-classroom-clicker: tick %lu\n", (unsigned long)counter);
        counter++;
        sleep_ms(500);
    }
}
