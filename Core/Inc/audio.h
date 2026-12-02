#ifndef AUDIO_H
#define AUDIO_H

#include <stdio.h>
#include <stdint.h>

void audio_init(void);
void audio_play_track(uint16_t track);
int audio_is_busy(void);


#endif
