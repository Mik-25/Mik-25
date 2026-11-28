#include <stdint.h>
#include "nrf52.h"
#include "board/dw20_board.h"
#include "gpio.h"
#include "delay.h"
#include "rtc.h"
#include "wdt.h"
#include "battery.h"
#include "oled_ssd1306.h"
#include "kx022.h"
#include "button.h"
#include "setmode.h"
#include "pedometer.h"
#include "ui.h"

#define ACCEL_PERIOD_TICKS 32U
#define BATTERY_PERIOD_TICKS 32768U
#define VIBRO_CLICK_MS 20U

static button_t button;
static setmode_t setmode;
static pedometer_t pedo;
static ui_page_t page = UI_PAGE_WATCH;
static ui_data_t uidata;

static const gpio_pin_t pin_vibro = {BOARD_VIBRO_PORT, BOARD_VIBRO_PIN};
static const gpio_pin_t pin_button = {BOARD_BUTTON_PORT, BOARD_BUTTON_PIN};

static volatile uint32_t vibro_off_ms;
static uint64_t ms_total;
static uint64_t ms_remainder;
static uint32_t tick_count;
static uint32_t last_day;
static int accel_ok;
static uint32_t prev_ticks;

static void vibro_start_ms(uint32_t ms)
{
    vibro_off_ms = ms;
    gpio_write(pin_vibro, 1);
}

static void vibro_tick(void)
{
    if (vibro_off_ms != 0U) {
        vibro_off_ms--;
        if (vibro_off_ms == 0U) {
            gpio_write(pin_vibro, 0);
        }
    }
}

int main(void)
{
    REG32(SCB_SCR) &= ~SCB_SCR_SLEEPDEEP;
    gpio_out_init(pin_vibro, 0);
    gpio_in_init(pin_button, GPIO_PULL_UP);

    oled_init();
    oled_test_pattern();
    delay_ms(700);

    accel_ok = kx022_init();
    battery_init();
    {
        uint32_t mv0 = 0U;
        uint8_t pct0 = 0U;

        uidata.batt_valid = battery_read(&mv0, &pct0);
        uidata.batt_mv = mv0;
        uidata.batt_pct = pct0;
    }
    pedometer_init(&pedo);
    setmode_reset(&setmode);
    clock_set(12U, 0U);
    last_day = clock_day();

    rtc_start();
    wdt_start();

    prev_ticks = rtc_now_ticks();

    for (;;) {
        int redraw = 0;
        uint8_t set_state = 0U;
        uint32_t now_ticks;
        uint32_t delta;
        uint32_t i;
        int raw_pressed;

        wdt_feed();

        now_ticks = rtc_now_ticks();
        delta = (uint32_t)(now_ticks - prev_ticks);
        if (delta == 0U) {
            wfi();
            continue;
        }
        prev_ticks = now_ticks;
        raw_pressed = gpio_read(pin_button) == 0;

        for (i = 0U; i < delta; i++) {
            int short_ev;
            int long_ev;
            unsigned actions;

            tick_count++;
            ms_remainder += 1000U;
            if (ms_remainder >= RTC_TICKS_PER_SEC) {
                ms_total += ms_remainder / RTC_TICKS_PER_SEC;
                ms_remainder %= RTC_TICKS_PER_SEC;
            }
            clock_advance_ticks(1U);
            vibro_tick();

            button_update(&button, raw_pressed, RTC_TICKS_PER_SEC);
            short_ev = button_take_short(&button);
            long_ev = button_take_long(&button);

            if (setmode.state != SETMODE_STATE_IDLE) {
                setmode_event_t ev = SETMODE_EVENT_TICK;

                if (long_ev != 0) {
                    ev = SETMODE_EVENT_LONG;
                } else if (short_ev != 0) {
                    ev = SETMODE_EVENT_SHORT;
                }
                actions = setmode_update(&setmode, ev);
            } else {
                if (long_ev != 0) {
                    actions = setmode_update(&setmode, SETMODE_EVENT_LONG);
                    page = UI_PAGE_WATCH;
                } else if (short_ev != 0) {
                    ui_next_page(&page);
                    actions = SETMODE_REDRAW | SETMODE_CLICK;
                } else {
                    actions = 0U;
                }
            }
            if ((actions & SETMODE_CLICK) != 0U) {
                vibro_start_ms(VIBRO_CLICK_MS);
            }
            if ((actions & SETMODE_REDRAW) != 0U) {
                redraw = 1;
            }

            if (clock_day() != last_day) {
                last_day = clock_day();
                pedometer_init(&pedo);
                redraw = 1;
            }
        }

        if ((tick_count % ACCEL_PERIOD_TICKS) < delta) {
            if (accel_ok != 0) {
                int16_t ax = 0;
                int16_t ay = 0;
                int16_t az = 0;

                if (kx022_read_mg(&ax, &ay, &az) != 0) {
                    int32_t mag = (int32_t)(ax < 0 ? -ax : ax) +
                                  (int32_t)(ay < 0 ? -ay : ay) +
                                  (int32_t)(az < 0 ? -az : az);

                    (void)pedometer_update(&pedo, mag, ms_total);
                }
            }
        }

        if ((tick_count % BATTERY_PERIOD_TICKS) < delta) {
            uint32_t mv = 0U;
            uint8_t pct = 0U;

            uidata.batt_valid = battery_read(&mv, &pct);
            uidata.batt_mv = mv;
            uidata.batt_pct = pct;
            redraw = 1;
        }

        if (setmode.state == SETMODE_STATE_HOUR) {
            set_state = 1U;
        } else if (setmode.state == SETMODE_STATE_MINUTE) {
            set_state = 2U;
        } else {
            set_state = 0U;
        }

        if (((tick_count % RTC_TICKS_PER_SEC) < delta) ||
            ((set_state != 0U) && ((tick_count % 128U) < delta))) {
            redraw = 1;
        }

        uidata.steps = pedo.steps;

        if (redraw != 0) {
            clock_get(&uidata.time);
            ui_draw(page, &uidata, set_state);
        }
    }
}
