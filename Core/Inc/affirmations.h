#ifndef AFFIRMATIONS_H
#define AFFIRMATIONS_H

#include <stdint.h>
#define LINES 12
#define PLAYABLE 5

typedef struct {
	uint16_t track;
	const char *line;
} Affirmation;

uint8_t affirmation_count(void);
const Affirmation *affirmation_at(uint8_t index);
const Affirmation *affirmation_pick(uint32_t entropy);

#endif
