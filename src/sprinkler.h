#ifndef SPRINKLER_H
#define SPRINKLER_H

#include "bh.h"

#define SPRINKLER_SPEED FIX16(0.5)
#define SPRINKLER_FRAMES_TIL_FIRE 90
#define SPRINKLER_FRAMES_TIL_REPAIR (60 * 30)
#define SPRINKLER_FRAMES_TIL_DECISION (16 * 2)
#define SPRINKLER_BULLET_SPEED FIX16(1.8)
#define SPRINKLER_SHOT_ANGLE_DIFF 128

struct Sprinkler_s {
    Critter c;
    u16 frames_til_repair;
    u16 frames_til_fire;
    u16 frames_til_decision;
    DroneState state;
    Spawner *spawner;
};

Sprinkler *Sprinkler_init(Board *board, fix16 x, fix16 y);
void Sprinkler_del(Sprinkler *d);

#endif
