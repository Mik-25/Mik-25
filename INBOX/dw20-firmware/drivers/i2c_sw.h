#ifndef I2C_SW_H
#define I2C_SW_H

#include <stdint.h>

typedef struct {
    uint8_t scl_port;
    uint8_t scl_pin;
    uint8_t sda_port;
    uint8_t sda_pin;
    uint32_t half_bit_delay_nops;
    uint32_t timeout_loops;
} i2c_sw_t;

void i2c_sw_init(const i2c_sw_t *bus);
int i2c_sw_write_reg(const i2c_sw_t *bus, uint8_t dev_addr, uint8_t reg, uint8_t value);
int i2c_sw_read_regs(const i2c_sw_t *bus, uint8_t dev_addr, uint8_t start_reg,
                     uint8_t *out, uint32_t len);

#endif
