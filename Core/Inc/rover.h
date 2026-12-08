#ifndef ROVER_H
#define ROVER_H

#include <stdint.h>

void rover_init(void);
void rover_on_sample(uint16_t mm);

#endif
