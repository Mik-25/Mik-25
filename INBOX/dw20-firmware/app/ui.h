#ifndef UI_H
#define UI_H

#include <stdint.h>
#include "rtc.h"

typedef enum {
    UI_PAGE_WATCH = 0,
    UI_PAGE_STEPS,
    UI_PAGE_BATTERY,
    UI_PAGE_COUNT
} ui_page_t;

typedef struct {
    wallclock_t time;
    uint32_t steps;
    uint8_t batt_pct;
    uint32_t batt_mv;
    int batt_valid;
} ui_data_t;

void ui_draw(ui_page_t page, const ui_data_t *data, uint8_t set_state);
void ui_next_page(ui_page_t *page);

#endif
