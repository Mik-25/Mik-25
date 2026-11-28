#include "pedometer.h"

void pedometer_init(pedometer_t *p)
{
    if (p == 0) {
        return;
    }
    p->average = 0;
    p->last_step_ms = 0U;
    p->steps = 0U;
    p->armed = 1U;
}

int pedometer_update(pedometer_t *p, int32_t magnitude_mg, uint64_t now_ms)
{
    int32_t deviation;

    if (p == 0) {
        return 0;
    }
    if (p->average == 0) {
        p->average = magnitude_mg;
        return 0;
    }
    p->average += (magnitude_mg - p->average) / 8;
    deviation = magnitude_mg - p->average;

    if (p->armed != 0U) {
        if ((deviation > PEDO_STEP_THRESHOLD_MG) || (deviation < -PEDO_STEP_THRESHOLD_MG)) {
            if ((now_ms - p->last_step_ms) >= PEDO_STEP_MIN_INTERVAL_MS) {
                p->last_step_ms = now_ms;
                p->steps++;
                p->armed = 0U;
                return 1;
            }
        }
    } else if ((deviation < PEDO_RELEASE_THRESHOLD_MG) &&
               (deviation > -PEDO_RELEASE_THRESHOLD_MG)) {
        p->armed = 1U;
    } else {
        /* peak still in progress */
    }
    return 0;
}
