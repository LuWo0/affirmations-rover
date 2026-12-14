#include "rover.h"

#include "affirmations.h"
#include "audio.h"
#include "band.h"
#include "main.h"
#include "oled.h"

#include <stdio.h>
#include <stdlib.h>

#define CRUISE_PERCENT 99
#define CLEAR_MS 500

void drive_set_speed(int left_percent, int right_percent);
void drive_stop(void);
void servo_start_wave(void);

enum {
	CRUISE,
	SPEAK,
	OCCUPIED,
	CLEARING
};

static uint8_t state = CRUISE;
static uint8_t streak = 0;
static uint32_t last_ms = 0;
static uint32_t clear_ms = 0;

static void enter_cruise(void) {
	streak = 0;
	state = CRUISE;
	oled_show_rest();
	drive_set_speed(CRUISE_PERCENT, CRUISE_PERCENT);
}

static uint32_t speak_entropy(void) {
	static uint8_t seeded = 0;

	if (!seeded) {
		srand(HAL_GetTick());
		seeded = 1;
	}
	return (uint32_t)rand();
}

static void enter_speak(void) {
	const Affirmation *line = affirmation_pick(speak_entropy());

	state = SPEAK;
	drive_stop();
	oled_show_speak();
	servo_start_wave();
	if (line != NULL) {
		audio_play_track(line->track);
		printf("trigger %u\r\n", line->track);
	}
}

void rover_init(void) {
	enter_cruise();
}

void rover_on_sample(uint16_t mm) {
	uint32_t now = HAL_GetTick();
	uint8_t in_band;
	uint8_t triggered = 0;

	if (last_ms != 0 && (now - last_ms) < SAMPLE_GAP_MS) {
		return;
	}
	last_ms = now;

	in_band = mm >= STOP_NEAR_MM && mm <= STOP_FAR_MM;
	if (!in_band) {
		streak = 0;
	} else if (streak < 5) {
		streak++;
		triggered = streak == 5;
	}

	if (state == CRUISE) {
		if (triggered) {
			enter_speak();
		}
		return;
	}

	if (state == SPEAK) {
		if (audio_is_busy()) {
			return;
		}
		if (in_band) {
			state = OCCUPIED;
		} else {
			state = CLEARING;
			clear_ms = now;
		}
		return;
	}

	if (state == OCCUPIED) {
		if (!in_band) {
			state = CLEARING;
			clear_ms = now;
		}
		return;
	}

	if (in_band) {
		state = OCCUPIED;
		return;
	}
	if ((now - clear_ms) >= CLEAR_MS) {
		enter_cruise();
	}
}
