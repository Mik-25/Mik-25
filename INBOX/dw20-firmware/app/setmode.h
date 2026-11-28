#ifndef SETMODE_H
#define SETMODE_H

#include <stdint.h>

#define SETMODE_TIMEOUT_TICKS 5120U

typedef enum {
    SETMODE_STATE_IDLE = 0,
    SETMODE_STATE_HOUR,
    SETMODE_STATE_MINUTE
} setmode_state_t;

typedef struct {
    setmode_state_t state;
    uint32_t ticks_since_input;
} setmode_t;

typedef enum {
    SETMODE_EVENT_NONE = 0,
    SETMODE_EVENT_SHORT,
    SETMODE_EVENT_LONG,
    SETMODE_EVENT_TICK
} setmode_event_t;

#define SETMODE_REDRAW 0x01U
#define SETMODE_CLICK  0x02U

void setmode_reset(setmode_t *s);
unsigned setmode_update(setmode_t *s, setmode_event_t ev);

#endif
