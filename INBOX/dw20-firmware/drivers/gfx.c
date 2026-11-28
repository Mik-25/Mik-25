#include "gfx.h"
#include "font.h"
#include <stdint.h>

static uint8_t framebuffer[GFX_W * GFX_HEIGHT / 8];

#define GFX_STRING_MAX 16
#define GFX_DIGITS_MAX 10

const uint8_t *gfx_buffer(void)
{
    return framebuffer;
}

void gfx_clear(void)
{
    for (uint32_t i = 0U; i < sizeof(framebuffer); i++) {
        framebuffer[i] = 0U;
    }
}

void gfx_pixel(int x, int y, int on)
{
    uint32_t index;

    if ((x < 0) || (x >= GFX_W) || (y < 0) || (y >= GFX_HEIGHT)) {
        return;
    }
    index = (uint32_t)x + ((uint32_t)y / 8U) * GFX_W;
    if (on != 0) {
        framebuffer[index] |= (uint8_t)(1U << (y & 7));
    } else {
        framebuffer[index] &= (uint8_t)~(1U << (y & 7));
    }
}

void gfx_hline(int x0, int x1, int y)
{
    int x;

    for (x = x0; x <= x1; x++) {
        gfx_pixel(x, y, 1);
    }
}

void gfx_vline(int x, int y0, int y1)
{
    int y;

    for (y = y0; y <= y1; y++) {
        gfx_pixel(x, y, 1);
    }
}

void gfx_fill_rect(int x, int y, int w, int h)
{
    int dx;
    int dy;

    for (dy = 0; dy < h; dy++) {
        for (dx = 0; dx < w; dx++) {
            gfx_pixel(x + dx, y + dy, 1);
        }
    }
}

void gfx_frame_rect(int x, int y, int w, int h)
{
    if ((w <= 0) || (h <= 0)) {
        return;
    }
    gfx_hline(x, x + w - 1, y);
    if (h > 1) {
        gfx_hline(x, x + w - 1, y + h - 1);
    }
    gfx_vline(x, y, y + h - 1);
    if (w > 1) {
        gfx_vline(x + w - 1, y, y + h - 1);
    }
}

void gfx_char(int x, int y, char c, int scale)
{
    const uint8_t *glyph = font3x5_get(c);
    int row;
    int col;

    if (scale < 1) {
        scale = 1;
    }
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 3; col++) {
            if ((glyph[row] & (1U << col)) != 0U) {
                if (scale == 1) {
                    gfx_pixel(x + col, y + row, 1);
                } else {
                    gfx_fill_rect(x + col * scale, y + row * scale, scale, scale);
                }
            }
        }
    }
}

int gfx_string(int x, int y, const char *s, int scale)
{
    int i;
    int cursor = x;

    if (s == 0) {
        return cursor;
    }
    if (scale < 1) {
        scale = 1;
    }
    for (i = 0; i < GFX_STRING_MAX; i++) {
        char c = s[i];

        if (c == '\0') {
            break;
        }
        gfx_char(cursor, y, c, scale);
        cursor += (FONT3X5_WIDTH + 1) * scale;
    }
    return cursor;
}

void gfx_number(int x, int y, uint32_t value, int digits, int scale)
{
    char buf[GFX_DIGITS_MAX + 1U];
    int pos = 0;
    int i;

    if ((digits < 1) || (digits > GFX_DIGITS_MAX)) {
        return;
    }
    for (i = digits - 1; i >= 0; i--) {
        buf[pos++] = (char)('0' + (int)(value % 10U));
        value /= 10U;
    }
    buf[pos] = '\0';
    (void)gfx_string(x, y, buf, scale);
}
