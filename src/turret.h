#ifndef TURRET_H
#define TURRET_H

#include "bh.h"

#define TURRET_FRAMES_TIL_ROTATE 10
#define TURRET_FRAMES_IDLE 60
#define TURRET_BULLET_SPEED FIX16(1.8)

enum TurretState_e {
    TURRET_STATE_IDLE,
    TURRET_STATE_FIRING
};

struct Turret_s {
    Hittable h;
    TurretState state;
    u16 frames_til_decision;
    u16 theta;
    s16 dir; 
    u8 laps;
    u8 board_col;
    u8 board_row;
};

Turret *Turret_init(Board *b, fix16 x, fix16 y);

#endif
