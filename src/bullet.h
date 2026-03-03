#ifndef BULLET_H
#define BULLET_H

#include "bh.h"

#define BULLET_MAX_PER_TEAM 20
#define BULLET_TTL 120

extern Bullet *BULLETS_ALL[NUM_TEAMS][BULLET_MAX_PER_TEAM];

struct Bullet_s {
    Physics p;
    u8 bullet_id;
    Team team;
};

void Bullet_all_init(void);

Bullet *Bullet_init(Board *b, fix16 x, fix16 y, fix16 dx, fix16 dy, Team t);
void Bullet_del(Bullet *b);
void Bullet_hit_effect(Bullet *b, Hittable *hit);

#endif
