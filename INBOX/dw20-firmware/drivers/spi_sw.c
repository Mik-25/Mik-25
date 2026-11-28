#include "spi_sw.h"
#include "gpio.h"
#include "delay.h"

static void spi_delay(const spi_sw_t *bus)
{
    if (bus->half_bit_delay_nops != 0U) {
        delay_cycles(bus->half_bit_delay_nops);
    }
}

static void spi_send_byte(const spi_sw_t *bus, uint8_t byte)
{
    uint32_t i;

    for (i = 0U; i < 8U; i++) {
        gpio_write((gpio_pin_t){bus->sck_port, bus->sck_pin}, 0);
        if ((byte & 0x80U) != 0U) {
            gpio_write((gpio_pin_t){bus->mosi_port, bus->mosi_pin}, 1);
        } else {
            gpio_write((gpio_pin_t){bus->mosi_port, bus->mosi_pin}, 0);
        }
        spi_delay(bus);
        gpio_write((gpio_pin_t){bus->sck_port, bus->sck_pin}, 1);
        spi_delay(bus);
        byte = (uint8_t)(byte << 1);
    }
}

void spi_sw_init(const spi_sw_t *bus)
{
    gpio_out_init((gpio_pin_t){bus->sck_port, bus->sck_pin}, 0);
    gpio_out_init((gpio_pin_t){bus->mosi_port, bus->mosi_pin}, 0);
    gpio_out_init((gpio_pin_t){bus->cs_port, bus->cs_pin}, 1);
}

void spi_sw_write(const spi_sw_t *bus, const uint8_t *data, uint32_t len)
{
    uint32_t i;

    if (data == 0) {
        return;
    }
    gpio_write((gpio_pin_t){bus->cs_port, bus->cs_pin}, 0);
    for (i = 0U; i < len; i++) {
        spi_send_byte(bus, data[i]);
    }
    gpio_write((gpio_pin_t){bus->cs_port, bus->cs_pin}, 1);
}
