#ifndef JUKEBOX_H
#define JUKEBOX_H

#define JUKEBOX_GAP_FRAMES 120
#define JUKEBOX_N_SONGS 3

struct Jukebox_s {
   u8 song_idx;
   u16 gap_frames_remaining;
};

void Jukebox_init(void);
void Jukebox_update(void);

#endif
