#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>

void battery_init(void);
int battery_read(uint32_t *millivolt, uint8_t *percent);

#endif
