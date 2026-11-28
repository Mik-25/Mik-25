#ifndef KX022_H
#define KX022_H

#include <stdint.h>

int kx022_init(void);
int kx022_read_mg(int16_t *x, int16_t *y, int16_t *z);

#endif
