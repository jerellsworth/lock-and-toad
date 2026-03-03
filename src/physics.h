#ifndef PHYSICS_H
#define PHYSICS_H

#include "bh.h"

#define PHYSICS_MAX_OBJECTS 80
#define PHYSICS_MAX_CALLBACKS 4

struct Physics_s {
    u16 phys_id;
    Board *board;

    fix16 x;
    fix16 y;
    fix16 dx;
    fix16 dy;
    fix16 ddx;
    fix16 ddy;
    fix16 width;
    fix16 height;
    fix16 collision_min_trim;
    fix16 collision_max_trim;

    fix16 next_x;
    fix16 next_y;
    fix16 next_dx;
    fix16 next_dy;

    fix16 collision_minx;
    fix16 collision_maxx;
    fix16 collision_miny;
    fix16 collision_maxy;

    Sprite *spr;
    const SpriteDefinition *spr_def;
    u8 pal;
    s16 spr_offset_x;
    s16 spr_offset_y;

    PhysicsUpdate update[PHYSICS_MAX_CALLBACKS];
    u8 num_update_callbacks;
    PhysicsDel del[PHYSICS_MAX_CALLBACKS];
    u8 num_del_callbacks;

    s16 ttl;
    u16 frames_frozen;

    bool stopped;

    bool _dbg_me;
};

void Physics_all_init(void);
void Physics_all_update(void);
void Physics_all_del(void);

Physics *Physics_init(u16 size, Board *board, fix16 x, fix16 y);
bool Physics_add_update_callback(Physics *p, PhysicsUpdate cb);
bool Physics_add_del_callback(Physics *p, PhysicsDel cb);
PhysicsUpdate Physics_pop_update_callback(Physics *p);
void Physics_del(Physics *p);
void Physics_add_sprite(Physics *p);

#endif
