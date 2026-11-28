#ifndef NRF52_H
#define NRF52_H

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

#define NRF_POWER_CLOCK_BASE 0x40000000UL
#define CLOCK_TASKS_HFCLKSTART   (NRF_POWER_CLOCK_BASE + 0x000UL)
#define CLOCK_TASKS_LFCLKSTART   (NRF_POWER_CLOCK_BASE + 0x008UL)
#define CLOCK_TASKS_LFCLKSTOP    (NRF_POWER_CLOCK_BASE + 0x00CUL)
#define CLOCK_EVENTS_HFCLKSTARTED (NRF_POWER_CLOCK_BASE + 0x140UL)
#define CLOCK_EVENTS_LFCLKSTARTED (NRF_POWER_CLOCK_BASE + 0x148UL)
#define CLOCK_LFCLKSRC           (NRF_POWER_CLOCK_BASE + 0x518UL)
#define CLOCK_LFCLKSTAT          (NRF_POWER_CLOCK_BASE + 0x51CUL)

#define CLOCK_LFCLKSRC_RC    0UL
#define CLOCK_LFCLKSRC_XTAL  1UL
#define CLOCK_LFCLKSTAT_STATE_RUNNING (1UL << 16)
#define CLOCK_LFCLKSTAT_SRC_RC        0UL
#define CLOCK_LFCLKSTAT_SRC_XTAL      (1UL << 1)

#define NRF_RTC1_BASE 0x40011000UL
#define RTC_TASKS_START   0x000UL
#define RTC_TASKS_STOP    0x004UL
#define RTC_TASKS_CLEAR   0x008UL
#define RTC_EVENTS_TICK   0x100UL
#define RTC_EVENTS_OVRFLW 0x104UL
#define RTC_EVTEN         0x340UL
#define RTC_EVTENSET      0x344UL
#define RTC_EVTENCLR      0x348UL
#define RTC_INTENSET      0x304UL
#define RTC_INTENCLR      0x308UL
#define RTC_COUNTER       0x504UL
#define RTC_PRESCALER     0x508UL
#define RTC_CC_BASE       0x540UL

#define RTC_EVTEN_TICK   (1UL << 0)
#define RTC_EVTEN_OVRFLW (1UL << 1)

#define NRF_SAADC_BASE 0x40007000UL
#define SAADC_TASKS_START  0x000UL
#define SAADC_TASKS_SAMPLE 0x008UL
#define SAADC_TASKS_STOP   0x00CUL
#define SAADC_EVENTS_STARTED 0x100UL
#define SAADC_EVENTS_END     0x114UL
#define SAADC_INTENSET     0x304UL
#define SAADC_ENABLE       0x500UL
#define SAADC_CH0_PSELP    0x510UL
#define SAADC_CH0_CONFIG   0x514UL
#define SAADC_RESOLUTION   0x5F0UL
#define SAADC_RESULT_PTR    0x62CUL
#define SAADC_RESULT_MAXCNT 0x630UL
#define SAADC_RESULT_AMOUNT 0x634UL

#define SAADC_ENABLE_ON 1UL
#define SAADC_PSELP_NC  0UL
#define SAADC_PSELP_AIN0 1UL
#define SAADC_RESOLUTION_12BIT 2UL
#define SAADC_CH_CONFIG_TACQ_40US (5UL << 16)
#define SAADC_CH_CONFIG_GAIN_1_6  (0UL << 8)
#define SAADC_CH_CONFIG_REFSEL_INTERNAL (0UL << 12)

#define NRF_WDT_BASE 0x40010000UL
#define WDT_TASKS_START 0x000UL
#define WDT_CRV         0x504UL
#define WDT_RREN        0x508UL
#define WDT_CONFIG      0x50CUL
#define WDT_RR0         0x600UL
#define WDT_RR_MAGIC    0x6E524635UL
#define WDT_CONFIG_SLEEP_RUN (1UL << 0)
#define WDT_CONFIG_HALT_PAUSE (1UL << 1)

#define NRF_GPIO0_BASE 0x50000000UL
#define NRF_GPIO1_BASE 0x50000300UL

#define GPIO_OUT     0x504UL
#define GPIO_OUTSET  0x508UL
#define GPIO_OUTCLR  0x50CUL
#define GPIO_IN      0x510UL
#define GPIO_DIR     0x514UL
#define GPIO_DIRSET  0x518UL
#define GPIO_DIRCLR  0x51CUL
#define GPIO_PIN_CNF(n) (0x700UL + 4UL * (n))

#define GPIO_CNF_DIR_OUTPUT   (1UL << 0)
#define GPIO_CNF_INPUT_DISCONNECT (1UL << 1)
#define GPIO_CNF_PULL_DOWN    (1UL << 2)
#define GPIO_CNF_PULL_UP      (3UL << 2)
#define GPIO_CNF_DRIVE_S0S1   (0UL << 8)

#define NVIC_ISER0 0xE000E100UL
#define NVIC_ICER0 0xE000E104UL
#define NVIC_ICPR0 0xE000E280UL
#define RTC1_IRQn 17U

#define SCB_SCR 0xE000ED10UL
#define SCB_SCR_SLEEPDEEP (1UL << 2)

__attribute__((always_inline)) static inline void wfi(void)
{
    __asm volatile ("wfi" ::: "memory");
}

__attribute__((always_inline)) static inline void dsb(void)
{
    __asm volatile ("dsb" ::: "memory");
}

__attribute__((always_inline)) static inline void isb(void)
{
    __asm volatile ("isb" ::: "memory");
}

#endif
