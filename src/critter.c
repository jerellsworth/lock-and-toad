#include "bh.h"

Critter *Critter_init(u16 size, Board *board, fix16 x, fix16 y) {
    Critter *c = (Critter *)Hittable_init(max(size, sizeof(Critter)), board, x, y);
    c->state = CRITTER_STATE_WALKING;
    return c;
}

void Critter_del(Critter *c) {
    Hittable_del((Hittable *)c);
}

void Critter_walk(Critter *c, fix16 dx, fix16 dy, bool strafing, bool force_anim) {
    if (c->state != CRITTER_STATE_WALKING) return;
    Physics *p = (Physics *)c;
    u8 anim;
    Direction dir;
    if (dx > 0) {
        dir = EAST;
        anim = CRITTER_ANIM_WALK;
    } else if (dx < 0) {
        dir = WEST;
        anim = CRITTER_ANIM_WALK;
    } else if (dy > 0) {
        dir = SOUTH;
        anim = CRITTER_ANIM_WALK;
    } else if (dy < 0) {
        dir = NORTH;
        anim = CRITTER_ANIM_WALK;
    } else {
        dir = c->dir;
        anim = CRITTER_ANIM_IDLE;
    }
    if (strafing) dir = c->dir;
    if (force_anim || anim != c->anim || dir != c->dir) {
        c->anim = anim;
        c->dir = dir;
        SPR_setAnim(
            p->spr,
            dir * CRITTER_N_ANIMS + anim
            );
    }
    p->dx = dx;
    p->dy = dy;
}

BoardGeo Critter_where_am_i_going(Critter *c) {
    fix16 x = ((Physics *)c)->x;
    fix16 y = ((Physics *)c)->y;
    switch (c->dir) {
        case NORTH:
            y -= (FIX16(9));
            break;
        case EAST:
            x += (FIX16(9));
            break;
        case SOUTH:
            y += (FIX16(9));
            break;
        case WEST:
            x -= (FIX16(9));
            break;
    }
    Hittable *fixed_block = NULL;
    BoardGeo base = Board_geo_at(((Physics *)c)->board, x, y, &fixed_block);
    if (fixed_block) return BOARD_GEO_WALL;
    return base;
}
