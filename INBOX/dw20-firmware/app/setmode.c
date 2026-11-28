#include "setmode.h"
#include "rtc.h"

void setmode_reset(setmode_t *s)
{
    if (s == 0) {
        return;
    }
    s->state = SETMODE_STATE_IDLE;
    s->ticks_since_input = 0U;
}

unsigned setmode_update(setmode_t *s, setmode_event_t ev)
{
    unsigned actions = 0U;

    if (s == 0) {
        return 0U;
    }
    if ((s->state != SETMODE_STATE_IDLE) && (ev == SETMODE_EVENT_TICK)) {
        if (s->ticks_since_input < 0xFFFFFFFFU) {
            s->ticks_since_input++;
        }
        if (s->ticks_since_input >= SETMODE_TIMEOUT_TICKS) {
            setmode_reset(s);
            actions |= SETMODE_REDRAW;
        }
        return actions;
    }

    if (ev == SETMODE_EVENT_LONG) {
        switch (s->state) {
        case SETMODE_STATE_IDLE:
            s->state = SETMODE_STATE_HOUR;
            s->ticks_since_input = 0U;
            actions |= SETMODE_REDRAW | SETMODE_CLICK;
            break;
        case SETMODE_STATE_HOUR:
            s->state = SETMODE_STATE_MINUTE;
            s->ticks_since_input = 0U;
            actions |= SETMODE_REDRAW | SETMODE_CLICK;
            break;
        case SETMODE_STATE_MINUTE:
        default:
            setmode_reset(s);
            actions |= SETMODE_REDRAW | SETMODE_CLICK;
            break;
        }
        return actions;
    }

    if (ev == SETMODE_EVENT_SHORT) {
        wallclock_t now;

        clock_get(&now);
        switch (s->state) {
        case SETMODE_STATE_HOUR:
            now.hour = (uint8_t)((now.hour + 1U) % 24U);
            clock_set(now.hour, now.minute);
            s->ticks_since_input = 0U;
            actions |= SETMODE_REDRAW | SETMODE_CLICK;
            break;
        case SETMODE_STATE_MINUTE:
            now.minute = (uint8_t)((now.minute + 1U) % 60U);
            clock_set(now.hour, now.minute);
            s->ticks_since_input = 0U;
            actions |= SETMODE_REDRAW | SETMODE_CLICK;
            break;
        case SETMODE_STATE_IDLE:
        default:
            break;
        }
        return actions;
    }

    return actions;
}
