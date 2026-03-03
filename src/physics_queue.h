#ifndef PHYSICS_QUEUE_H
#define PHYSICS_QUEUE_H

#include "bh.h"

#define PHYSICS_QUEUE_MAX_LEN 8
#define MAX_PARTICLES 8

struct PhysicsQueueRequest_s {
    Board *board;
    fix16 x;
    fix16 y;
    fix16 dx;
    fix16 dy;
    u8 pal;
    u16 ttl;
    s16 spr_offset_x;
    s16 spr_offset_y;
    const SpriteDefinition* spr_def;
    u8 anim;
};

void Physics_queue_init(void);
void Physics_queue_process(void);
void Physics_queue_del(void);

bool Physics_queue_add(PhysicsQueueRequest *r);
void Physics_queue_explosion(Physics *parent, u8 pal);
bool Physics_queue_full(void);

#endif
