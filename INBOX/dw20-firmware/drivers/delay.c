#include "delay.h"
#include "board/dw20_board.h"

void delay_cycles(uint32_t cycles)
{
    if (cycles < 4U) {
        return;
    }
    cycles /= 4U;
    __asm volatile (
        "1: subs %0, %0, #1\n"
        "   bne 1b"
        : "+r" (cycles)
        :
        : "cc"
    );
}

void delay_us(uint32_t us)
{
    uint64_t cycles = (uint64_t)us * (uint64_t)(CPU_FREQ_HZ / 1000000UL);

    if (cycles > 0xFFFFFFFFUL) {
        cycles = 0xFFFFFFFFUL;
    }
    delay_cycles((uint32_t)cycles);
}

void delay_ms(uint32_t ms)
{
    while (ms-- != 0U) {
        delay_us(1000U);
    }
}
