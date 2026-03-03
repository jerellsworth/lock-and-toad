#ifndef PLAYER_CHAR_H
#define PLAYER_CHAR_H

#include "bh.h"

#define PLAYER_CHAR_SPEED FIX16(1.5)
#define PLAYER_CHAR_SHOOT_FRAMES 28
#define PLAYER_CHAR_KICK_FRAMES 25
#define PLAYER_CHAR_KICK_ACTION_FRAME 14
#define PLAYER_CHAR_BULLET_SPEED FIX16(1.8)
#define PLAYER_CHAR_PUSH_FRAMES 30
#define PLAYER_CHAR_MAX_HP 4

extern bool PLAYER_CHAR_INVINCIBILITY;

struct PlayerChar_s {
    Critter c;
    Player *player;
    Hittable *pushing;
    u16 push_frames;
    bool strafing;
};

PlayerChar *PlayerChar_init(Board *b, fix16 x, fix16 y);
void PlayerChar_del(PlayerChar *pc);
bool PlayerChar_shoot(PlayerChar *pc);
bool PlayerChar_kick(PlayerChar *pc);
void PlayerChar_align_to_grid(PlayerChar *pc);

#endif
