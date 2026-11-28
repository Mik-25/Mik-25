#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rtc.h"
#include "button.h"
#include "setmode.h"
#include "pedometer.h"
#include "font.h"

static int failures;

#define CHECK(cond) do { \
    if (!(cond)) { printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); failures++; } \
} while (0)

static void test_clock_set_get(void)
{
    wallclock_t t;

    clock_set(10, 30);
    clock_advance_ticks(RTC_TICKS_PER_SEC * 90U);
    clock_get(&t);
    CHECK(t.hour == 10);
    CHECK(t.minute == 31);
    CHECK(t.second == 30);

    clock_set(23, 59);
    clock_advance_ticks(60UL * RTC_TICKS_PER_SEC);
    clock_get(&t);
    CHECK(t.hour == 0);
    CHECK(t.minute == 0);
    CHECK(clock_day() == 1U);
}

static void test_clock_clamp(void)
{
    clock_set(200, 250);
    clock_advance_ticks(0);
    {
        wallclock_t t;
        clock_get(&t);
        CHECK(t.hour == 23);
        CHECK(t.minute == 59);
    }
}

static void test_elapsed_ms(void)
{
    uint64_t ms = rtc_elapsed_ms(1024U, 0U);

    CHECK(ms == 1000U);
    CHECK(rtc_elapsed_ms(5U, 0U) == 4U);
    CHECK(rtc_elapsed_ms(10U, 4294967290U) == 15U);
}

static void test_button_short_press(void)
{
    button_t b;
    int i;
    int shorts = 0;
    int longs = 0;

    memset(&b, 0, sizeof(b));
    for (i = 0; i < 20; i++) {
        button_update(&b, 1, 1024U);
    }
    for (i = 0; i < 20; i++) {
        button_update(&b, 0, 1024U);
    }
    shorts = button_take_short(&b);
    longs = button_take_long(&b);
    CHECK(shorts == 1);
    CHECK(longs == 0);
    CHECK(button_take_short(&b) == 0);
}

static void test_button_bounce(void)
{
    button_t b;
    int i;

    memset(&b, 0, sizeof(b));
    for (i = 0; i < 100; i++) {
        button_update(&b, (i % 2) != 0, 1024U);
    }
    CHECK(button_take_short(&b) == 0);
    CHECK(button_take_long(&b) == 0);
}

static void test_button_long_press(void)
{
    button_t b;
    int i;
    int got_long = 0;
    int got_short = 0;

    memset(&b, 0, sizeof(b));
    for (i = 0; i < 2100; i++) {
        button_update(&b, 1, 1024U);
    }
    got_long = button_take_long(&b);
    CHECK(got_long == 1);
    for (i = 0; i < 20; i++) {
        button_update(&b, 0, 1024U);
    }
    got_short = button_take_short(&b);
    CHECK(got_short == 0);
}

static void test_setmode_flow(void)
{
    setmode_t s;
    wallclock_t t;
    unsigned actions;
    int i;

    setmode_reset(&s);
    clock_set(10, 30);

    actions = setmode_update(&s, SETMODE_EVENT_LONG);
    CHECK(s.state == SETMODE_STATE_HOUR);
    CHECK((actions & SETMODE_CLICK) != 0U);

    for (i = 0; i < 3; i++) {
        actions = setmode_update(&s, SETMODE_EVENT_SHORT);
    }
    clock_get(&t);
    CHECK(t.hour == 13);
    CHECK(t.minute == 30);

    actions = setmode_update(&s, SETMODE_EVENT_LONG);
    CHECK(s.state == SETMODE_STATE_MINUTE);

    for (i = 0; i < 30; i++) {
        (void)setmode_update(&s, SETMODE_EVENT_SHORT);
    }
    clock_get(&t);
    CHECK(t.minute == 0);
    CHECK(t.hour == 13);

    actions = setmode_update(&s, SETMODE_EVENT_LONG);
    CHECK(s.state == SETMODE_STATE_IDLE);
}

static void test_setmode_timeout(void)
{
    setmode_t s;
    unsigned actions;
    int i;

    setmode_reset(&s);
    (void)setmode_update(&s, SETMODE_EVENT_LONG);
    CHECK(s.state == SETMODE_STATE_HOUR);
    for (i = 0; i < (int)SETMODE_TIMEOUT_TICKS; i++) {
        actions = setmode_update(&s, SETMODE_EVENT_TICK);
    }
    CHECK(s.state == SETMODE_STATE_IDLE);
    CHECK((actions & SETMODE_REDRAW) != 0U);
}

static void test_pedometer_counts_steps(void)
{
    pedometer_t p;
    uint64_t ms = 0U;
    int i;
    int steps = 0;
    int32_t mag;

    pedometer_init(&p);
    for (i = 0; i < 600; i++) {
        switch (i % 4) {
        case 0: mag = 1400; break;
        case 1: mag = 1000; break;
        case 2: mag = 600; break;
        default: mag = 1000; break;
        }
        steps += pedometer_update(&p, mag, ms);
        ms += 100U;
    }
    CHECK(steps > 100);
    CHECK(p.steps == (uint32_t)steps);
}

static void test_pedometer_ignores_rest(void)
{
    pedometer_t p;
    uint64_t ms = 0U;
    int i;
    int steps = 0;

    pedometer_init(&p);
    for (i = 0; i < 1000; i++) {
        steps += pedometer_update(&p, 1000 + (i % 3) - 1, ms);
        ms += 10U;
    }
    CHECK(steps == 0);
}

static void test_pedometer_rejects_fast_jitter(void)
{
    pedometer_t p;
    uint64_t ms = 0U;
    int i;
    int steps = 0;

    pedometer_init(&p);
    for (i = 0; i < 500; i++) {
        steps += pedometer_update(&p, (i % 2 == 0) ? 1600 : 400, ms);
        ms += 50U;
    }
    CHECK(steps == 1);
}

static void dump_glyph(char c)
{
    const uint8_t *g = font3x5_get(c);
    int row;
    int col;

    for (row = 0; row < 5; row++) {
        printf("  ");
        for (col = 0; col < 3; col++) {
            printf("%c", (g[row] & (1U << col)) ? '#' : '.');
        }
        printf("\n");
    }
}

static void test_font_glyphs(void)
{
    const char *order = "  %+- .0123456789:";
    int i;

    printf("Font glyphs (3x5):\n");
    for (i = 0; order[i] != '\0'; i++) {
        if (order[i] == ' ') {
            continue;
        }
        printf("'%c':\n", order[i]);
        dump_glyph(order[i]);
    }
    CHECK(font3x5_get('z') == font3x5_get(' '));
}

int main(void)
{
    test_clock_set_get();
    test_clock_clamp();
    test_elapsed_ms();
    test_button_short_press();
    test_button_bounce();
    test_button_long_press();
    test_setmode_flow();
    test_setmode_timeout();
    test_pedometer_counts_steps();
    test_pedometer_ignores_rest();
    test_pedometer_rejects_fast_jitter();
    test_font_glyphs();

    if (failures != 0) {
        printf("\n%d TEST(S) FAILED\n", failures);
        return 1;
    }
    printf("\nALL TESTS PASSED\n");
    return 0;
}
