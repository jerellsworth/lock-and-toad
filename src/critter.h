#ifndef CRITTER_H
#define CRITTER_H

#include "bh.h"

#define CRITTER_COLLISION_TRIM FIX16(4)

enum CritterAnim_e {
    CRITTER_ANIM_IDLE,
    CRITTER_ANIM_WALK,
    CRITTER_ANIM_KICK,
    CRITTER_ANIM_SHOOT,
    CRITTER_ANIM_SPAWN,
    CRITTER_N_ANIMS
};

enum CritterState_e {
    CRITTER_STATE_WALKING,
    CRITTER_STATE_KICKING,
    CRITTER_STATE_SHOOTING
};

struct Critter_s {
    Hittable h;
    Direction dir;
    u8 anim;
    CritterState state;
    u8 frames_in_state;
};

Critter *Critter_init(u16 size, Board *board, fix16 x, fix16 y);
void Critter_del(Critter *c);

void Critter_walk(Critter *c, fix16 dx, fix16 dy, bool strafing, bool force_anim);
BoardGeo Critter_where_am_i_going(Critter *c);

#endif
