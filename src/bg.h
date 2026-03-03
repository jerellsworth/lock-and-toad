#ifndef BG_H
#define BG_H

#include "bh.h"

#define BG_FRAMES_TIL_FADE 3600

enum BGAnim_e {
    BG_ANIM_RESET,
    BG_ANIM_SUNSET,
    BG_ANIM_GREENS,
    BG_ANIM_DESERT,
    BG_ANIM_ENERGY,
    NUM_BG_ANIM
};

struct BG_s {
    BGAnim anim;
    u16 frames_til_next;
    const u16 *tgt_pal;
};

void BG_init(u16 *tile_idx);
void BG_update(void);
void BG_del(void);

#endif
