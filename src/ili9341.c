#include "ili9341.h"

#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "pins.h"

#define TFT_SPI spi0
// ILI9341 is rated for 10 MHz writes but modules reliably run much faster.
// Lower this if the picture is corrupted (e.g. with long jumper wires).
#ifndef TFT_SPI_HZ
#define TFT_SPI_HZ 32000000
#endif

// MADCTL: portrait, BGR panel order. 0x88 (MY) puts the module's pin header
// at the top, as mounted in the enclosure. Use 0x48 (MX) if the picture is
// upside down.
#ifndef TFT_MADCTL
#define TFT_MADCTL 0x88
#endif

#define CMD_SWRESET 0x01
#define CMD_SLPIN 0x10
#define CMD_SLPOUT 0x11
#define CMD_GAMSET 0x26
#define CMD_DISPOFF 0x28
#define CMD_DISPON 0x29
#define CMD_CASET 0x2A
#define CMD_PASET 0x2B
#define CMD_RAMWR 0x2C
#define CMD_MADCTL 0x36
#define CMD_VSCRSADD 0x37
#define CMD_PIXFMT 0x3A
#define CMD_FRMCTR1 0xB1
#define CMD_DFUNCTR 0xB6
#define CMD_PWCTR1 0xC0
#define CMD_PWCTR2 0xC1
#define CMD_VMCTR1 0xC5
#define CMD_VMCTR2 0xC7
#define CMD_GMCTRP1 0xE0
#define CMD_GMCTRN1 0xE1
#define CMD_3GAMMA 0xF2

static void send_command(uint8_t cmd, const uint8_t *data, size_t len) {
    gpio_put(PIN_TFT_CS, 0);
    gpio_put(PIN_TFT_DC, 0);
    spi_write_blocking(TFT_SPI, &cmd, 1);
    if (len) {
        gpio_put(PIN_TFT_DC, 1);
        spi_write_blocking(TFT_SPI, data, len);
    }
    gpio_put(PIN_TFT_CS, 1);
}

#define CMD(c, ...)                                         \
    do {                                                    \
        static const uint8_t d_[] = {__VA_ARGS__};          \
        send_command((c), d_, sizeof d_);                   \
    } while (0)

void ili9341_init(void) {
    spi_init(TFT_SPI, TFT_SPI_HZ);
    gpio_set_function(PIN_TFT_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_TFT_MOSI, GPIO_FUNC_SPI);

    const uint pins[] = {PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RESET, PIN_TFT_LED};
    for (unsigned i = 0; i < sizeof pins / sizeof pins[0]; i++) {
        gpio_init(pins[i]);
        gpio_set_dir(pins[i], GPIO_OUT);
        gpio_put(pins[i], 1);
    }
    gpio_put(PIN_TFT_LED, 0);

    gpio_put(PIN_TFT_RESET, 0);
    sleep_ms(10);
    gpio_put(PIN_TFT_RESET, 1);
    sleep_ms(120);

    send_command(CMD_SWRESET, NULL, 0);
    sleep_ms(150);

    CMD(CMD_PWCTR1, 0x23);
    CMD(CMD_PWCTR2, 0x10);
    CMD(CMD_VMCTR1, 0x3E, 0x28);
    CMD(CMD_VMCTR2, 0x86);
    CMD(CMD_MADCTL, TFT_MADCTL);
    CMD(CMD_VSCRSADD, 0x00);
    CMD(CMD_PIXFMT, 0x55);  // 16 bits per pixel
    CMD(CMD_FRMCTR1, 0x00, 0x18);
    CMD(CMD_DFUNCTR, 0x08, 0x82, 0x27);
    CMD(CMD_3GAMMA, 0x00);
    CMD(CMD_GAMSET, 0x01);
    CMD(CMD_GMCTRP1, 0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08, 0x4E, 0xF1, 0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00);
    CMD(CMD_GMCTRN1, 0x00, 0x0E, 0x14, 0x03, 0x11, 0x07, 0x31, 0xC1, 0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F);

    send_command(CMD_SLPOUT, NULL, 0);
    sleep_ms(120);

    ili9341_fill_rect(0, 0, ILI9341_WIDTH, ILI9341_HEIGHT, COLOR_BLACK);
    send_command(CMD_DISPON, NULL, 0);
    sleep_ms(20);
    gpio_put(PIN_TFT_LED, 1);
}

void ili9341_set_power(bool on) {
    if (on) {
        send_command(CMD_SLPOUT, NULL, 0);
        sleep_ms(120);
        send_command(CMD_DISPON, NULL, 0);
        gpio_put(PIN_TFT_LED, 1);
    } else {
        gpio_put(PIN_TFT_LED, 0);
        send_command(CMD_DISPOFF, NULL, 0);
        send_command(CMD_SLPIN, NULL, 0);
        sleep_ms(5);
    }
}

// Selects the drawing window and leaves CS low, DC high for pixel data.
static void begin_window(int x, int y, int w, int h) {
    uint16_t x1 = x + w - 1, y1 = y + h - 1;
    uint8_t col[] = {x >> 8, x & 0xFF, x1 >> 8, x1 & 0xFF};
    uint8_t row[] = {y >> 8, y & 0xFF, y1 >> 8, y1 & 0xFF};
    send_command(CMD_CASET, col, sizeof col);
    send_command(CMD_PASET, row, sizeof row);
    uint8_t cmd = CMD_RAMWR;
    gpio_put(PIN_TFT_CS, 0);
    gpio_put(PIN_TFT_DC, 0);
    spi_write_blocking(TFT_SPI, &cmd, 1);
    gpio_put(PIN_TFT_DC, 1);
}

static void end_window(void) {
    gpio_put(PIN_TFT_CS, 1);
}

static bool clip(int *x, int *y, int *w, int *h) {
    if (*x < 0) { *w += *x; *x = 0; }
    if (*y < 0) { *h += *y; *y = 0; }
    if (*x + *w > ILI9341_WIDTH) *w = ILI9341_WIDTH - *x;
    if (*y + *h > ILI9341_HEIGHT) *h = ILI9341_HEIGHT - *y;
    return *w > 0 && *h > 0;
}

void ili9341_fill_rect(int x, int y, int w, int h, uint16_t color) {
    if (!clip(&x, &y, &w, &h)) {
        return;
    }
    uint8_t line[2 * ILI9341_WIDTH];
    for (int i = 0; i < w; i++) {
        line[2 * i] = color >> 8;
        line[2 * i + 1] = color & 0xFF;
    }
    begin_window(x, y, w, h);
    for (int j = 0; j < h; j++) {
        spi_write_blocking(TFT_SPI, line, 2 * w);
    }
    end_window();
}

static void draw_char(int x, int y, char c, const font_t *font, uint16_t fg, uint16_t bg) {
    int w = font->width, h = font->height;
    if (x < 0 || y < 0 || x + w > ILI9341_WIDTH || y + h > ILI9341_HEIGHT) {
        return;
    }
    const uint8_t *glyph = font_glyph(font, c);
    uint8_t buf[2 * 16 * 32];  // fonts up to 16x32
    if (w * h * 2 > (int)sizeof buf) {
        return;
    }
    uint8_t *p = buf;
    for (int row = 0; row < h; row++) {
        const uint8_t *bits = glyph + row * font->row_bytes;
        for (int col = 0; col < w; col++) {
            uint16_t color = (bits[col >> 3] & (0x80 >> (col & 7))) ? fg : bg;
            *p++ = color >> 8;
            *p++ = color & 0xFF;
        }
    }
    begin_window(x, y, w, h);
    spi_write_blocking(TFT_SPI, buf, p - buf);
    end_window();
}

int ili9341_draw_text(int x, int y, const char *text, const font_t *font, uint16_t fg, uint16_t bg) {
    for (; *text; text++) {
        draw_char(x, y, *text, font, fg, bg);
        x += font->width;
    }
    return x;
}
