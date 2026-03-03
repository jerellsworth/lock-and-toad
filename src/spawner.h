#ifndef SPAWNER_H
#define SPAWNER_H

#include "bh.h"

#define SPAWNER_MAX_SPAWNERS 8
#define SPAWNER_WAIT_FRAMES 180

struct Spawner_s {
    u16 spawner_id;
    Board *board;
    u8 row;
    u8 col;
    Drone *drone;
    fix16 collision_minx;
    fix16 collision_maxx;
    fix16 collision_miny;
    fix16 collision_maxy;
    u16 wait_frames;
    bool bonus_round;
};

void Spawner_all_init(void);
void Spawner_all_update(void);
void Spawner_all_del(void);

Spawner *Spawner_init(Board *b, u8 col, u8 row, bool bonus_round);

#endif
