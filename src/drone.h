#ifndef DRONE_H
#define DRONE_H

#include "bh.h"

#define DRONE_SPEED FIX16(0.5)
#define DRONE_SPEED_CHASE FIX16(0.5)
#define DRONE_FRAMES_TIL_LOOK 15
#define DRONE_FRAMES_TIL_DECISION 30
#define DRONE_FRAMES_TIL_DECISION_PATROL 32
#define DRONE_FRAMES_TIL_FORGET 600
#define DRONE_FRAMES_TIL_FIRE_CHASE 60
#define DRONE_FRAMES_TIL_FIRE_SHOOT 30
#define DRONE_FRAMES_IN_SHOOT 120
#define DRONE_FRAMES_IN_SPAWN (6 * 7)
#define DRONE_FIRE_VARIATION 10
#define DRONE_BULLET_SPEED FIX16(1.8)

enum DroneState_e {
    DRONE_STATE_SPAWN,
    DRONE_STATE_PATROL,
    DRONE_STATE_CHASE,
    DRONE_STATE_SHOOT
};

struct Drone_s {
    Critter c;
    u16 frames_til_look;
    u16 frames_til_decision;
    u16 frames_til_forget;
    u16 frames_til_fire;
    DroneState state;
    Spawner *spawner;
    bool bonus_round;
};

Drone *Drone_init(Board *board, fix16 x, fix16 y, bool bonus_round);
void Drone_del(Drone *d);
void Drone_update(Drone *d);

#endif
