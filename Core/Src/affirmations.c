#include "affirmations.h"
#include <stddef.h>
// TODO: Add more affirmations, but we may not need this since we are not displaying them to the screen

static const Affirmation affirmations[LINES] = {
		{1, "This is a test"},
		{2, "If a mediocre middle-aged man can do it with confidence, you can do it with spite."},
		{3, "You're wicked smart."},
		{4, "You got this, kid."},
		{5, "Your brain's wicked strong."},
		{6, "Smarter than a Harvard kid."},
		{7, "One more chapter, you got it."},
		{8, "Wicked good work today."},
		{9, "Never quit, keep going."},
		{10, "You're gonna ace this test."},
		{11, "Every page makes you smarter."},
		{12, "Wicked proud of you."},
};

uint8_t affirmation_count(void) {
	return PLAYABLE;
}

const Affirmation* affirmation_at(uint8_t index) {
	if (index >= LINES || index < 0)
		return NULL;
	return &affirmations[index];
}

const Affirmation *affirmation_pick(uint32_t entropy) {
	uint8_t count = affirmation_count();

	if (count == 0)
		return NULL;
	return affirmation_at((uint8_t)(entropy % count));
}
