#include "ui.h"
#include "gfx.h"
#include "font.h"
#include "oled_ssd1306.h"

static void ui_time_string(const wallclock_t *t, char *buf, int size)
{
    int i = 0;

    if ((t == 0) || (buf == 0) || (size < 6)) {
        return;
    }
    buf[i++] = (char)('0' + (t->hour / 10U));
    buf[i++] = (char)('0' + (t->hour % 10U));
    buf[i++] = ':';
    buf[i++] = (char)('0' + (t->minute / 10U));
    buf[i++] = (char)('0' + (t->minute % 10U));
    buf[i] = '\0';
}

static void ui_number_string(uint32_t value, char *buf, int size)
{
    char tmp[11];
    int n = 0;
    int i;
    int pos = 0;

    if ((buf == 0) || (size < 2)) {
        return;
    }
    do {
        if (n < 10) {
            tmp[n++] = (char)('0' + (value % 10U));
        }
        value /= 10U;
    } while (value > 0U);
    if ((n >= size) || (n == 0)) {
        buf[0] = '\0';
        return;
    }
    for (i = n - 1; i >= 0; i--) {
        buf[pos++] = tmp[i];
    }
    buf[pos] = '\0';
}

static int ui_text_len(const char *s)
{
    int len = 0;

    while ((s[len] != '\0') && (len < 11)) {
        len++;
    }
    return len;
}

static void ui_field_marker(int x, int y, int w, uint8_t active)
{
    if (active != 0U) {
        gfx_frame_rect(x - 1, y + 5 * 4 + 2, w + 2, 3);
    }
}

void ui_draw(ui_page_t page, const ui_data_t *data, uint8_t set_state)
{
    char buf[12];
    const wallclock_t *t = (data != 0) ? &data->time : 0;

    gfx_clear();
    if (page == UI_PAGE_WATCH) {
        if (t != 0) {
            int x = (GFX_W - (5 * (FONT3X5_WIDTH + 1) - 1) * 4) / 2;
            int field_w = 2 * (FONT3X5_WIDTH + 1) * 4 - 4;

            ui_time_string(t, buf, (int)sizeof(buf));
            (void)gfx_string(x, 14, buf, 4);
            ui_field_marker(x, 14, field_w, set_state == 1U);
            ui_field_marker(x + 2 * (FONT3X5_WIDTH + 1) * 4, 14, field_w,
                            set_state == 2U);
            buf[0] = (char)('0' + (t->second / 10U));
            buf[1] = (char)('0' + (t->second % 10U));
            buf[2] = '\0';
            (void)gfx_string(GFX_W - 2 * (FONT3X5_WIDTH + 1), 40, buf, 1);
        }
        if ((data != 0) && (data->batt_valid != 0)) {
            ui_number_string((uint32_t)data->batt_pct, buf, (int)sizeof(buf));
            (void)gfx_string(4, 2, buf, 1);
            gfx_char(4 + ui_text_len(buf) * (FONT3X5_WIDTH + 1), 2, '%', 1);
        }
        if (data != 0) {
            ui_number_string(data->steps, buf, (int)sizeof(buf));
            (void)gfx_string(4, 56, buf, 1);
        }
    } else if (page == UI_PAGE_STEPS) {
        if (data != 0) {
            int len;
            int x;

            ui_number_string(data->steps, buf, (int)sizeof(buf));
            len = ui_text_len(buf);
            x = (GFX_W - (len * (FONT3X5_WIDTH + 1) - 1) * 4) / 2;
            (void)gfx_string(x, 20, buf, 4);
        }
    } else if (page == UI_PAGE_BATTERY) {
        if ((data != 0) && (data->batt_valid != 0)) {
            int x = (GFX_W - 3 * (FONT3X5_WIDTH + 1) * 4) / 2;

            ui_number_string((uint32_t)data->batt_pct, buf, (int)sizeof(buf));
            (void)gfx_string(x, 18, buf, 4);
            gfx_char(x + 3 * (FONT3X5_WIDTH + 1) * 4, 18, '%', 4);
            ui_number_string(data->batt_mv, buf, (int)sizeof(buf));
            (void)gfx_string((GFX_W - ui_text_len(buf) * (FONT3X5_WIDTH + 1)) / 2, 44, buf, 1);
        } else {
            gfx_char((GFX_W - FONT3X5_WIDTH * 4) / 2, 26, '-', 4);
        }
    } else {
        /* unknown page: blank */
    }
    oled_flush();
}

void ui_next_page(ui_page_t *page)
{
    if (page == 0) {
        return;
    }
    if (*page >= UI_PAGE_BATTERY) {
        *page = UI_PAGE_WATCH;
    } else {
        *page = (ui_page_t)(*page + 1);
    }
}
