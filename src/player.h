#ifndef PLAYER_H
#define PLAYER_H

#include "bh.h"

#define PLAYER_MAX_PLAYERS 4

extern Player *PLAYER_ALL[PLAYER_MAX_PLAYERS];

struct Player_s {
    u8 player_id;
    u8 joy;
    u8 ai;
    PlayerChar *pc;
    u8 pause_cooldown;
    u16 score;

    bool dbg_emergency_win_button;
};

void Player_all_init(void);
void Player_all_update(void);
void Player_all_del(void);

Player *Player_init(u8 joy, u8 ai);
void Player_update(Player *p);
void Player_del(Player *p);
void Player_set_pc(Player *p, PlayerChar *pc);

#endif
