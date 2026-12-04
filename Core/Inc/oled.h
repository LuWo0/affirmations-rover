#ifndef OLED_H
#define OLED_H

#define OLED_ADDR 0x3D
#define OLED_WIDTH 128
#define OLED_PAGES 8
#define GLYPH_W 5

#include <stdint.h>



void oled_init(void);
void oled_show_line(const char *text);
void oled_show_frame(const uint8_t frame[8][128]);
void oled_show_rest(void);
void oled_show_speak(void);

#endif
