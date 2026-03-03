#ifndef BOSS_HEAD_H
#define BOSS_HEAD_H

#include "bh.h"

struct BossHead_s {
    Hittable h;
};

BossHead *BossHead_init(Board *b, fix16 x, fix16 y);

#endif
