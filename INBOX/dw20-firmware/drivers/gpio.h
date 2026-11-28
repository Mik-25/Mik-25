#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

typedef enum {
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP = 1,
    GPIO_PULL_DOWN = 2
} gpio_pull_t;

typedef struct {
    uint8_t port;
    uint8_t pin;
} gpio_pin_t;

void gpio_out_init(gpio_pin_t p, int initial_level);
void gpio_in_init(gpio_pin_t p, gpio_pull_t pull);
void gpio_write(gpio_pin_t p, int level);
int gpio_read(gpio_pin_t p);

#endif
