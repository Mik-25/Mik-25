#include "button.h"

void button_update(button_t *b, int raw_pressed, uint32_t tick_hz)
{
    uint32_t long_ticks;

    if ((b == 0) || (tick_hz == 0U)) {
        return;
    }
    long_ticks = 2UL * tick_hz;
    if (long_ticks > 0xFFFEUL) {
        long_ticks = 0xFFFEUL;
    }
    if (long_ticks == 0UL) {
        long_ticks = 1UL;
    }

    if (raw_pressed != 0) {
        if (b->stable_pressed != 0U) {
            if (b->held_reported != 0U) {
                if (b->hold_ticks < 0xFFFFU) {
                    b->hold_ticks++;
                }
                if ((b->long_fired == 0U) && ((uint32_t)b->hold_ticks >= long_ticks)) {
                    b->long_fired = 1U;
                    b->long_pending = 1U;
                }
            }
        } else {
            if (b->counter < 0xFFU) {
                b->counter++;
            }
            if (b->counter >= BUTTON_DEBOUNCE_TICKS) {
                b->stable_pressed = 1U;
                b->held_reported = 1U;
                b->long_fired = 0U;
                b->hold_ticks = 0U;
                b->counter = 0U;
            }
        }
    } else {
        if (b->stable_pressed != 0U) {
            if (b->counter < 0xFFU) {
                b->counter++;
            }
            if (b->counter >= BUTTON_DEBOUNCE_TICKS) {
                if ((b->held_reported != 0U) && (b->long_fired == 0U)) {
                    b->short_pending = 1U;
                }
                b->stable_pressed = 0U;
                b->held_reported = 0U;
                b->counter = 0U;
                b->hold_ticks = 0U;
            }
        } else {
            b->counter = 0U;
        }
    }
}

int button_take_short(button_t *b)
{
    int pending;

    if (b == 0) {
        return 0;
    }
    pending = (int)b->short_pending;
    b->short_pending = 0U;
    return pending;
}

int button_take_long(button_t *b)
{
    int pending;

    if (b == 0) {
        return 0;
    }
    pending = (int)b->long_pending;
    b->long_pending = 0U;
    return pending;
}
