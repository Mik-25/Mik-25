#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#define BUTTON_DEBOUNCE_TICKS 8U

typedef struct {
    uint8_t stable_pressed;
    uint8_t held_reported;
    uint8_t long_fired;
    uint8_t counter;
    uint8_t short_pending;
    uint8_t long_pending;
    uint16_t hold_ticks;
} button_t;

void button_update(button_t *b, int raw_pressed, uint32_t tick_hz);
int button_take_short(button_t *b);
int button_take_long(button_t *b);

#endif
