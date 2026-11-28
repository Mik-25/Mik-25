#include "battery.h"
#include "nrf52.h"
#include "board/dw20_board.h"

#define SAADC_FULLSCALE_MV 3600UL
#define SAADC_MAX_CODE 4095UL

static const uint32_t batt_lut_mv[11] = {
    3300, 3520, 3625, 3685, 3730, 3765,
    3800, 3850, 3920, 3990, 4200
};

#if BOARD_BATT_AIN > 0

static __attribute__((aligned(4))) uint16_t adc_sample[1];

void battery_init(void)
{
    REG32(NRF_SAADC_BASE + SAADC_ENABLE) = SAADC_ENABLE_ON;
    REG32(NRF_SAADC_BASE + SAADC_CH0_PSELP) = (uint32_t)BOARD_BATT_AIN;
    REG32(NRF_SAADC_BASE + SAADC_RESOLUTION) = SAADC_RESOLUTION_12BIT;
    REG32(NRF_SAADC_BASE + SAADC_CH0_CONFIG) =
        SAADC_CH_CONFIG_TACQ_40US | SAADC_CH_CONFIG_GAIN_1_6 |
        SAADC_CH_CONFIG_REFSEL_INTERNAL;
}

static int saadc_sample_once(uint16_t *out)
{
    uint32_t timeout;

    adc_sample[0] = 0U;
    REG32(NRF_SAADC_BASE + SAADC_RESULT_PTR) = (uint32_t)(uintptr_t)adc_sample;
    REG32(NRF_SAADC_BASE + SAADC_RESULT_MAXCNT) = 1UL;
    REG32(NRF_SAADC_BASE + SAADC_EVENTS_STARTED) = 0UL;
    REG32(NRF_SAADC_BASE + SAADC_TASKS_START) = 1UL;
    for (timeout = 0U; timeout < 100000U; timeout++) {
        if (REG32(NRF_SAADC_BASE + SAADC_EVENTS_STARTED) != 0UL) {
            break;
        }
    }
    if (timeout >= 100000U) {
        REG32(NRF_SAADC_BASE + SAADC_TASKS_STOP) = 1UL;
        return 0;
    }
    REG32(NRF_SAADC_BASE + SAADC_EVENTS_END) = 0UL;
    REG32(NRF_SAADC_BASE + SAADC_TASKS_SAMPLE) = 1UL;
    for (timeout = 0U; timeout < 100000U; timeout++) {
        if (REG32(NRF_SAADC_BASE + SAADC_EVENTS_END) != 0UL) {
            break;
        }
    }
    REG32(NRF_SAADC_BASE + SAADC_TASKS_STOP) = 1UL;
    if (timeout >= 100000U) {
        return 0;
    }
    *out = adc_sample[0];
    return 1;
}

int battery_read(uint32_t *millivolt, uint8_t *percent)
{
    uint16_t code = 0U;
    uint32_t mv;
    int i;
    int pct;

    if ((millivolt == 0) || (percent == 0)) {
        return 0;
    }
    if (!saadc_sample_once(&code)) {
        return 0;
    }
    if (code > SAADC_MAX_CODE) {
        code = (uint16_t)SAADC_MAX_CODE;
    }
    mv = ((uint32_t)code * SAADC_FULLSCALE_MV * BOARD_BATT_DIVIDER_NUM) /
         (SAADC_MAX_CODE * BOARD_BATT_DIVIDER_DEN);
    pct = 0;
    for (i = 0; i < 11; i++) {
        if (mv >= batt_lut_mv[i]) {
            pct = i * 10;
        }
    }
    if (mv >= 4200UL) {
        pct = 100;
    }
    if (mv < 3300UL) {
        pct = 0;
    }
    *millivolt = mv;
    *percent = (uint8_t)pct;
    return 1;
}

#else

void battery_init(void)
{
}

int battery_read(uint32_t *millivolt, uint8_t *percent)
{
    (void)millivolt;
    (void)percent;
    return 0;
}

#endif
