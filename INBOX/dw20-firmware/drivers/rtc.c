#include "rtc.h"
#include "nrf52.h"
#include "board/dw20_board.h"

#define RTC_PRESCALER_1024HZ 31UL

static volatile uint32_t rtc_tick_flag;

void RTC1_Handler(void)
{
    if (REG32(NRF_RTC1_BASE + RTC_EVENTS_TICK) != 0UL) {
        REG32(NRF_RTC1_BASE + RTC_EVENTS_TICK) = 0UL;
        rtc_tick_flag = 1U;
    }
    if (REG32(NRF_RTC1_BASE + RTC_EVENTS_OVRFLW) != 0UL) {
        REG32(NRF_RTC1_BASE + RTC_EVENTS_OVRFLW) = 0UL;
    }
}

static int lfclk_start(void)
{
    uint32_t timeout;

    REG32(NRF_POWER_CLOCK_BASE + CLOCK_LFCLKSRC) =
        BOARD_USE_XTAL_LFCLK ? CLOCK_LFCLKSRC_XTAL : CLOCK_LFCLKSRC_RC;
    REG32(NRF_POWER_CLOCK_BASE + CLOCK_EVENTS_LFCLKSTARTED) = 0UL;
    REG32(NRF_POWER_CLOCK_BASE + CLOCK_TASKS_LFCLKSTART) = 1UL;
    for (timeout = 0U; timeout < 5000000U; timeout++) {
        if (REG32(NRF_POWER_CLOCK_BASE + CLOCK_EVENTS_LFCLKSTARTED) != 0UL) {
            break;
        }
    }
    if (timeout >= 5000000U) {
        return 0;
    }
    return 1;
}

static void lfclk_fallback_rc(void)
{
    uint32_t timeout;

    REG32(NRF_POWER_CLOCK_BASE + CLOCK_TASKS_LFCLKSTOP) = 1UL;
    REG32(NRF_POWER_CLOCK_BASE + CLOCK_LFCLKSRC) = CLOCK_LFCLKSRC_RC;
    REG32(NRF_POWER_CLOCK_BASE + CLOCK_EVENTS_LFCLKSTARTED) = 0UL;
    REG32(NRF_POWER_CLOCK_BASE + CLOCK_TASKS_LFCLKSTART) = 1UL;
    for (timeout = 0U; timeout < 5000000U; timeout++) {
        if (REG32(NRF_POWER_CLOCK_BASE + CLOCK_EVENTS_LFCLKSTARTED) != 0UL) {
            break;
        }
    }
}

void rtc_start(void)
{
    if (!lfclk_start()) {
        lfclk_fallback_rc();
    }
    REG32(NRF_RTC1_BASE + RTC_TASKS_STOP) = 1UL;
    REG32(NRF_RTC1_BASE + RTC_PRESCALER) = RTC_PRESCALER_1024HZ;
    REG32(NRF_RTC1_BASE + RTC_EVTENSET) = RTC_EVTEN_TICK | RTC_EVTEN_OVRFLW;
    REG32(NRF_RTC1_BASE + RTC_INTENSET) = RTC_EVTEN_TICK;
    REG32(NRF_RTC1_BASE + RTC_EVENTS_TICK) = 0UL;
    REG32(NRF_RTC1_BASE + RTC_EVENTS_OVRFLW) = 0UL;
    REG32(NRF_RTC1_BASE + RTC_TASKS_CLEAR) = 1UL;
    REG32(NRF_RTC1_BASE + RTC_TASKS_START) = 1UL;
    REG32(NVIC_ICPR0) = (1UL << RTC1_IRQn);
    REG32(NVIC_ISER0) = (1UL << RTC1_IRQn);
    isb();
}

uint32_t rtc_now_ticks(void)
{
    uint32_t a;
    uint32_t b;

    do {
        a = REG32(NRF_RTC1_BASE + RTC_COUNTER);
        b = REG32(NRF_RTC1_BASE + RTC_COUNTER);
    } while (a != b);
    return a;
}

int rtc_take_tick(void)
{
    int pending = (int)rtc_tick_flag;

    rtc_tick_flag = 0U;
    return pending;
}
