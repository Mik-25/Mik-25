#include "rtc.h"

#define TICKS_PER_DAY (86400UL * RTC_TICKS_PER_SEC)

static uint32_t ticks_of_day;
static uint32_t day_counter;

void clock_set(uint8_t hour, uint8_t minute)
{
    uint32_t t;

    if (hour > 23U) {
        hour = 23U;
    }
    if (minute > 59U) {
        minute = 59U;
    }
    t = (uint32_t)hour * 3600UL * RTC_TICKS_PER_SEC;
    t += (uint32_t)minute * 60UL * RTC_TICKS_PER_SEC;
    t += ticks_of_day % RTC_TICKS_PER_SEC;
    ticks_of_day = t;
}

void clock_get(wallclock_t *out)
{
    uint32_t t;
    uint32_t secs;

    if (out == 0) {
        return;
    }
    t = ticks_of_day;
    secs = t / RTC_TICKS_PER_SEC;
    out->second = (uint8_t)(secs % 60U);
    out->minute = (uint8_t)((secs / 60U) % 60U);
    out->hour = (uint8_t)(secs / 3600U);
}

void clock_advance_ticks(uint32_t ticks)
{
    uint32_t next = ticks_of_day + ticks;

    if (next >= TICKS_PER_DAY) {
        day_counter += next / TICKS_PER_DAY;
        next = next % TICKS_PER_DAY;
    }
    ticks_of_day = next;
}

uint32_t clock_to_ticks(const wallclock_t *t)
{
    uint32_t secs;

    if (t == 0) {
        return 0U;
    }
    secs = ((uint32_t)t->hour * 3600UL) + ((uint32_t)t->minute * 60UL) + (uint32_t)t->second;
    return secs * RTC_TICKS_PER_SEC;
}

uint64_t rtc_elapsed_ms(uint32_t now_ticks, uint32_t prev_ticks)
{
    uint32_t delta = (uint32_t)(now_ticks - prev_ticks);

    return ((uint64_t)delta * 1000UL) / RTC_TICKS_PER_SEC;
}

uint32_t clock_day(void)
{
    return day_counter;
}
