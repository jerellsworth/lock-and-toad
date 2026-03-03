#ifndef CHAINGUN_H
#define CHAINGUN_H

#define CHAINGUN_FRAMES_TIL_DECISION 30
#define CHAINGUN_FRAMES_TIL_WARMUP 60
#define CHAINGUN_FRAMES_TIL_COOLDOWN 60
#define CHAINGUN_FRAMES_TIL_STOP_FIRING 120
#define CHAINGUN_FRAMES_TIL_FIRE 15
#define CHAINGUN_FIRE_VARIATION 20
#define CHAINGUN_BULLET_SPEED FIX16(1.8)

enum ChaingunState_e {
    CHAINGUN_STATE_IDLE,
    CHAINGUN_STATE_SPINUP,
    CHAINGUN_STATE_SHOOT,
    CHAINGUN_STATE_SPINDOWN
};

struct Chaingun_s {
    Hittable h;
    ChaingunState state;
    u16 frames_til_decision;
    u16 frames_til_fire;
    u8 board_col;
    u8 board_row;
};

Chaingun *Chaingun_init(Board *board, fix16 x, fix16 y);

#endif
