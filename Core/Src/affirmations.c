#include "affirmations.h"
#include <stddef.h>
// TODO: Add more affirmations, but we may not need this since we are not displaying them to the screen

static const Affirmation affirmations[LINES] = {
		{1, "This is a test"},
		{2, "If a mediocre middle-aged man can do it with confidence, you can do it with spite."},
		{3, ""},
		{4, ""},
		{5, ""},
		{6, ""},
		{7, ""},
		{8, ""},
		{9, ""},
		{10, ""},
		{11, ""},
		{12, ""},
};

uint8_t affirmation_count(void) {
	return LINES;
}

const Affirmation* affirmation_at(uint8_t index) {
	if (index >= LINES || index < 0)
		return NULL;
	return &affirmations[index];
}
