#include "gpio.h"
#include "nrf52.h"

static uint32_t gpio_base(const gpio_pin_t *p)
{
    return (p->port == 0U) ? NRF_GPIO0_BASE : NRF_GPIO1_BASE;
}

static int gpio_valid(const gpio_pin_t *p)
{
    if ((p->port > 1U) || (p->pin > 31U)) {
        return 0;
    }
    return 1;
}

void gpio_out_init(gpio_pin_t p, int initial_level)
{
    uint32_t base;

    if (!gpio_valid(&p)) {
        return;
    }
    base = gpio_base(&p);
    REG32(base + GPIO_PIN_CNF(p.pin)) =
        GPIO_CNF_DIR_OUTPUT | GPIO_CNF_INPUT_DISCONNECT | GPIO_CNF_DRIVE_S0S1;
    gpio_write(p, initial_level);
    REG32(base + GPIO_DIRSET) = (1UL << p.pin);
}

void gpio_in_init(gpio_pin_t p, gpio_pull_t pull)
{
    uint32_t base;
    uint32_t cnf;

    if (!gpio_valid(&p)) {
        return;
    }
    base = gpio_base(&p);
    cnf = GPIO_CNF_INPUT_DISCONNECT;
    if (pull == GPIO_PULL_UP) {
        cnf |= GPIO_CNF_PULL_UP;
    } else if (pull == GPIO_PULL_DOWN) {
        cnf |= GPIO_CNF_PULL_DOWN;
    } else {
        /* no pull */
    }
    REG32(base + GPIO_PIN_CNF(p.pin)) = cnf;
    REG32(base + GPIO_DIRCLR) = (1UL << p.pin);
}

void gpio_write(gpio_pin_t p, int level)
{
    uint32_t base;

    if (!gpio_valid(&p)) {
        return;
    }
    base = gpio_base(&p);
    if (level != 0) {
        REG32(base + GPIO_OUTSET) = (1UL << p.pin);
    } else {
        REG32(base + GPIO_OUTCLR) = (1UL << p.pin);
    }
}

int gpio_read(gpio_pin_t p)
{
    uint32_t base;

    if (!gpio_valid(&p)) {
        return 0;
    }
    base = gpio_base(&p);
    return (REG32(base + GPIO_IN) & (1UL << p.pin)) ? 1 : 0;
}
