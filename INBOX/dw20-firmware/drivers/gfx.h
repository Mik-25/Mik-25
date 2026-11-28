#ifndef GFX_H_INCLUDED
#define GFX_H_INCLUDED

#include <stdint.h>

#define GFX_W 128
#define GFX_HEIGHT 64

const uint8_t *gfx_buffer(void);
void gfx_clear(void);
void gfx_pixel(int x, int y, int on);
void gfx_hline(int x0, int x1, int y);
void gfx_vline(int x, int y0, int y1);
void gfx_fill_rect(int x, int y, int w, int h);
void gfx_frame_rect(int x, int y, int w, int h);
void gfx_char(int x, int y, char c, int scale);
int gfx_string(int x, int y, const char *s, int scale);
void gfx_number(int x, int y, uint32_t value, int digits, int scale);

#endif
