#include "kx022.h"
#include "i2c_sw.h"
#include "board/dw20_board.h"

#define KX022_I2C_ADDR BOARD_ACCEL_I2C_ADDR
#define KX022_REG_XOUT_L 0x06
#define KX022_REG_WHO_AM_I 0x0F
#define KX022_REG_CNTL1 0x18
#define KX022_REG_CNTL2 0x19
#define KX022_REG_ODCNTL 0x1B
#define KX022_WHO_AM_I_VALUE 0x15
#define KX022_CNTL1_ON_HIGHRES 0xC0
#define KX022_CNTL2_SRST 0x80
#define KX022_ODR_50HZ 0x02

static const i2c_sw_t accel_bus = {
    BOARD_ACCEL_I2C_SCL_PORT, BOARD_ACCEL_I2C_SCL_PIN,
    BOARD_ACCEL_I2C_SDA_PORT, BOARD_ACCEL_I2C_SDA_PIN,
    BOARD_ACCEL_I2C_DELAY_NOPS,
    10000U
};

int kx022_init(void)
{
    uint8_t who = 0U;
    uint32_t i;

    i2c_sw_init(&accel_bus);
    if (!i2c_sw_read_regs(&accel_bus, KX022_I2C_ADDR, KX022_REG_WHO_AM_I, &who, 1U)) {
        return 0;
    }
    if (who != KX022_WHO_AM_I_VALUE) {
        return 0;
    }
    if (!i2c_sw_write_reg(&accel_bus, KX022_I2C_ADDR, KX022_REG_CNTL1, 0x00)) {
        return 0;
    }
    if (!i2c_sw_write_reg(&accel_bus, KX022_I2C_ADDR, KX022_REG_ODCNTL, KX022_ODR_50HZ)) {
        return 0;
    }
    if (!i2c_sw_write_reg(&accel_bus, KX022_I2C_ADDR, KX022_REG_CNTL1, KX022_CNTL1_ON_HIGHRES)) {
        return 0;
    }
    for (i = 0U; i < 20U; i++) {
        if (i2c_sw_read_regs(&accel_bus, KX022_I2C_ADDR, KX022_REG_CNTL1, &who, 1U)) {
            if ((who & KX022_CNTL2_SRST) == 0U) {
                break;
            }
        }
    }
    return 1;
}

int kx022_read_mg(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t raw[6];
    int32_t mx;
    int32_t my;
    int32_t mz;

    if ((x == 0) || (y == 0) || (z == 0)) {
        return 0;
    }
    if (!i2c_sw_read_regs(&accel_bus, KX022_I2C_ADDR, KX022_REG_XOUT_L, raw, 6U)) {
        return 0;
    }
    mx = (int32_t)(int16_t)((uint16_t)raw[0] | ((uint16_t)raw[1] << 8));
    my = (int32_t)(int16_t)((uint16_t)raw[2] | ((uint16_t)raw[3] << 8));
    mz = (int32_t)(int16_t)((uint16_t)raw[4] | ((uint16_t)raw[5] << 8));
    *x = (int16_t)((mx * 8000) / 32768);
    *y = (int16_t)((my * 8000) / 32768);
    *z = (int16_t)((mz * 8000) / 32768);
    return 1;
}
