#include "i2c_sw.h"
#include "gpio.h"
#include "delay.h"

static void line_low(const gpio_pin_t *p)
{
    gpio_out_init(*p, 0);
}

static void line_release(const gpio_pin_t *p)
{
    gpio_in_init(*p, GPIO_PULL_UP);
}

static int line_read(const gpio_pin_t *p)
{
    return gpio_read(*p);
}

static void i2c_delay(const i2c_sw_t *bus)
{
    delay_cycles(bus->half_bit_delay_nops + 1U);
}

static void i2c_start(const i2c_sw_t *bus)
{
    const gpio_pin_t sda = {bus->sda_port, bus->sda_pin};
    const gpio_pin_t scl = {bus->scl_port, bus->scl_pin};

    line_release(&sda);
    line_release(&scl);
    i2c_delay(bus);
    line_low(&sda);
    i2c_delay(bus);
    line_low(&scl);
}

static void i2c_stop(const i2c_sw_t *bus)
{
    const gpio_pin_t sda = {bus->sda_port, bus->sda_pin};
    const gpio_pin_t scl = {bus->scl_port, bus->scl_pin};

    line_low(&sda);
    i2c_delay(bus);
    line_release(&scl);
    i2c_delay(bus);
    line_release(&sda);
    i2c_delay(bus);
}

static int i2c_write_byte(const i2c_sw_t *bus, uint8_t byte)
{
    const gpio_pin_t sda = {bus->sda_port, bus->sda_pin};
    const gpio_pin_t scl = {bus->scl_port, bus->scl_pin};
    uint32_t i;
    uint32_t timeout;
    int ack;

    for (i = 0U; i < 8U; i++) {
        if ((byte & 0x80U) != 0U) {
            line_release(&sda);
        } else {
            line_low(&sda);
        }
        i2c_delay(bus);
        line_release(&scl);
        i2c_delay(bus);
        line_low(&scl);
        byte = (uint8_t)(byte << 1);
    }
    line_release(&sda);
    i2c_delay(bus);
    line_release(&scl);
    for (timeout = 0U; timeout < bus->timeout_loops; timeout++) {
        if (line_read(&scl) != 0) {
            break;
        }
    }
    if (timeout >= bus->timeout_loops) {
        line_low(&scl);
        return 0;
    }
    i2c_delay(bus);
    ack = (line_read(&sda) == 0);
    line_low(&scl);
    return ack;
}

static uint8_t i2c_read_byte(const i2c_sw_t *bus, int send_ack)
{
    const gpio_pin_t sda = {bus->sda_port, bus->sda_pin};
    const gpio_pin_t scl = {bus->scl_port, bus->scl_pin};
    uint32_t i;
    uint32_t timeout;
    uint8_t value = 0U;

    line_release(&sda);
    for (i = 0U; i < 8U; i++) {
        i2c_delay(bus);
        line_release(&scl);
        for (timeout = 0U; timeout < bus->timeout_loops; timeout++) {
            if (line_read(&scl) != 0) {
                break;
            }
        }
        value = (uint8_t)(value << 1);
        if (line_read(&sda) != 0) {
            value |= 1U;
        }
        i2c_delay(bus);
        line_low(&scl);
    }
    if (send_ack != 0) {
        line_low(&sda);
    } else {
        line_release(&sda);
    }
    i2c_delay(bus);
    line_release(&scl);
    i2c_delay(bus);
    line_low(&scl);
    line_release(&sda);
    return value;
}

static int i2c_address(const i2c_sw_t *bus, uint8_t dev_addr, int read)
{
    uint8_t frame = (uint8_t)((uint8_t)(dev_addr << 1) | (read != 0 ? 1U : 0U));

    return i2c_write_byte(bus, frame);
}

void i2c_sw_init(const i2c_sw_t *bus)
{
    const gpio_pin_t scl = {bus->scl_port, bus->scl_pin};
    const gpio_pin_t sda = {bus->sda_port, bus->sda_pin};

    line_release(&scl);
    line_release(&sda);
}

int i2c_sw_write_reg(const i2c_sw_t *bus, uint8_t dev_addr, uint8_t reg, uint8_t value)
{
    int ok;

    i2c_start(bus);
    ok = i2c_address(bus, dev_addr, 0);
    if (ok) {
        ok = i2c_write_byte(bus, reg);
    }
    if (ok) {
        ok = i2c_write_byte(bus, value);
    }
    i2c_stop(bus);
    return ok;
}

int i2c_sw_read_regs(const i2c_sw_t *bus, uint8_t dev_addr, uint8_t start_reg,
                     uint8_t *out, uint32_t len)
{
    uint32_t i;
    int ok;

    if ((out == 0) || (len == 0U)) {
        return 0;
    }
    i2c_start(bus);
    ok = i2c_address(bus, dev_addr, 0);
    if (ok) {
        ok = i2c_write_byte(bus, start_reg);
    }
    if (!ok) {
        i2c_stop(bus);
        return 0;
    }
    i2c_start(bus);
    ok = i2c_address(bus, dev_addr, 1);
    if (!ok) {
        i2c_stop(bus);
        return 0;
    }
    for (i = 0U; i < len; i++) {
        out[i] = i2c_read_byte(bus, (i + 1U) < len);
    }
    i2c_stop(bus);
    return 1;
}
