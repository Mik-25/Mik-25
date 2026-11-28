#ifndef SPI_SW_H
#define SPI_SW_H

#include <stdint.h>

typedef struct {
    uint8_t sck_port;
    uint8_t sck_pin;
    uint8_t mosi_port;
    uint8_t mosi_pin;
    uint8_t cs_port;
    uint8_t cs_pin;
    uint32_t half_bit_delay_nops;
} spi_sw_t;

void spi_sw_init(const spi_sw_t *bus);
void spi_sw_write(const spi_sw_t *bus, const uint8_t *data, uint32_t len);

#endif
