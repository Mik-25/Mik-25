#ifndef PEDOMETER_H
#define PEDOMETER_H

#include <stdint.h>

#define PEDO_STEP_MIN_INTERVAL_MS 280U
#define PEDO_STEP_THRESHOLD_MG 150
#define PEDO_RELEASE_THRESHOLD_MG 60

typedef struct {
    int32_t average;
    uint64_t last_step_ms;
    uint32_t steps;
    uint8_t armed;
} pedometer_t;

void pedometer_init(pedometer_t *p);
int pedometer_update(pedometer_t *p, int32_t magnitude_mg, uint64_t now_ms);

#endif
