#ifndef RTC_H
#define RTC_H

#include <stdint.h>

#define RTC_TICKS_PER_SEC 1024U

typedef struct {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} wallclock_t;

void rtc_start(void);
uint32_t rtc_now_ticks(void);
uint64_t rtc_elapsed_ms(uint32_t now_ticks, uint32_t prev_ticks);
int rtc_take_tick(void);
void clock_set(uint8_t hour, uint8_t minute);
void clock_get(wallclock_t *out);
void clock_advance_ticks(uint32_t ticks);
uint32_t clock_to_ticks(const wallclock_t *t);
uint32_t clock_day(void);

#endif
