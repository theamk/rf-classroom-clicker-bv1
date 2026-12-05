// Minimal ILI9341 240x320 TFT driver (write-only SPI), landscape 320x240.

#ifndef ILI9341_H
#define ILI9341_H

#include <stdint.h>

#include "font.h"

#define ILI9341_WIDTH 320
#define ILI9341_HEIGHT 240

#define RGB565(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

#define COLOR_BLACK RGB565(0, 0, 0)
#define COLOR_WHITE RGB565(255, 255, 255)
#define COLOR_GRAY RGB565(110, 110, 110)
#define COLOR_RED RGB565(255, 0, 0)
#define COLOR_GREEN RGB565(0, 255, 0)
#define COLOR_BLUE RGB565(0, 0, 255)
#define COLOR_YELLOW RGB565(255, 255, 0)
#define COLOR_NAVY RGB565(0, 0, 128)

void ili9341_init(void);
void ili9341_fill_rect(int x, int y, int w, int h, uint16_t color);
// Draws text clipped to the screen; returns the x after the last character.
int ili9341_draw_text(int x, int y, const char *text, const font_t *font, uint16_t fg, uint16_t bg);

#endif
