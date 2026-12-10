#include "battery.h"

#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "pins.h"

// ADC reference is the Pico's 3.3 V rail.
#define ADC_REF_MV 3300
#define DIVIDER_RATIO 2

void battery_hw_init(void) {
    gpio_init(PICO_VBUS_PIN);
    gpio_set_dir(PICO_VBUS_PIN, GPIO_IN);
#if BATTERY_SENSE
    adc_init();
    adc_gpio_init(PIN_BATTERY_SENSE);
#endif
}

uint32_t battery_hw_read_mv(void) {
#if BATTERY_SENSE
    adc_select_input(PIN_BATTERY_SENSE - 26);
    return (uint32_t)adc_read() * ADC_REF_MV * DIVIDER_RATIO / 4095;
#else
    return 4200;  // pretend: switch on, full battery
#endif
}

bool battery_hw_usb_present(void) {
    return gpio_get(PICO_VBUS_PIN);
}
