#include "bh.h"

Hittable *HITTABLE_ALL[HITTABLE_MAX_OBJECTS];

void _Hittable_del(Physics *p) {
    Hittable *h = (Hittable *)p;
    HITTABLE_ALL[h->hittable_id] = NULL;
}

void Hittable_all_init(void) {
    for (u8 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        HITTABLE_ALL[i] = NULL;
    }
}

bool _Hittable_update(Physics *p) {
    Hittable *h = (Hittable *)p;
    if (
        h->kicked
        && (
            (p->ddx > 0 && p->dx >= 0)
            || (p->ddx < 0 && p->dx <= 0)
            || (p->ddy > 0 && p->dy >= 0)
            || (p->ddy < 0 && p->dy <= 0)
        )
    ) {
        p->ddx = 0;
        p->dx = 0;
        p->ddy = 0;
        p->dy = 0;
        Hittable_align_to_grid((Hittable *)p);
        h->kicked = FALSE;
        if (h->on_stop_slide) {
            h->on_stop_slide(h);
        }
    }
    return FALSE;
}

Hittable *Hittable_init(u16 size, Board *board, fix16 x, fix16 y) {
    for (u8 id = 0; id < HITTABLE_MAX_OBJECTS; ++id) {
        if (!HITTABLE_ALL[id]) {
            Hittable *h = (Hittable *)Physics_init(
                max(size, sizeof(Hittable)),
                board,
                x,
                y
            );
            h->hittable_id = id;
            HITTABLE_ALL[id] = h;
            Physics_add_del_callback((Physics *)h, _Hittable_del);
            Physics_add_update_callback((Physics *)h, _Hittable_update);
            return h;
        }
    }
    return NULL;
}

void Hittable_del(Hittable *h) {
    Physics_del((Physics *)h);
}

bool Hittable_get_hit(Hittable *h, Bullet *other, bool *deleted) {
    --h->hp;
    *deleted = FALSE;
    if (h->on_hit) {
        if(h->on_hit(h, other)) {
            return TRUE;
        }
    }
    if (h->hp == 0) {
        Hittable_del(h);
        *deleted = TRUE;
        return TRUE;
    }
    return FALSE;
}

void Hittable_get_kicked(Hittable *h, Direction d, fix16 velocity) {
    Physics *p = (Physics *)h;
    switch (d) {
        case NORTH:
            p->ddy = HITTABLE_KICK_DRAG;
            p->dy = -velocity;
            h->kicked_dir = NORTH;
            break;
        case EAST:
            p->ddx = -HITTABLE_KICK_DRAG;
            p->dx = velocity;
            h->kicked_dir = EAST;
            break;
        case SOUTH:
            p->ddy = -HITTABLE_KICK_DRAG;
            p->dy = velocity;
            h->kicked_dir = SOUTH;
            break;
        case WEST:
            p->ddx = HITTABLE_KICK_DRAG;
            p->dx = -velocity;
            h->kicked_dir = WEST;
            break;
    }
    h->kicked = TRUE;
    if (h->on_move) {
        h->on_move(h);
    }
}

Hittable *Hittable_get_at(fix16 x, fix16 y) {
    // TODO this needs to be optimized. Break screen into sectors and just
    // look at sector
    for (u8 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h = HITTABLE_ALL[i];
        if (!h) continue;
        Physics *p = (Physics *)h;
        if (x >= p->collision_minx
            && x <= p->collision_maxx
            && y >= p->collision_miny
            && y <= p->collision_maxy
            ) {
            return h;
        }
    }
    return NULL;
}

void _Hittable_align_to_grid_help(Hittable *h1) {
    if (h1->aligned) return;
    Physics *p1 = (Physics *)h1;
    p1->x = FIX16((fix16ToRoundedInt((p1->x - FIX16(p1->spr_offset_x)) >> 4) << 4) + p1->spr_offset_x);
    p1->y = FIX16((fix16ToRoundedInt((p1->y - FIX16(p1->spr_offset_y)) >> 4) << 4) + p1->spr_offset_y);
    h1->aligned = TRUE;
    if (p1->spr) {
        SPR_setPosition(
            p1->spr,
            fix16ToRoundedInt(p1->x) + p1->spr_offset_x,
            fix16ToRoundedInt(p1->y) + p1->spr_offset_y
        );
    }
    fix16 h1_collision_minx = p1->x + FIX16(p1->spr_offset_x) + p1->collision_min_trim;
    fix16 h1_collision_maxx = h1_collision_minx + p1->width - DELTA - p1->collision_max_trim;
    fix16 h1_collision_miny = p1->y + FIX16(p1->spr_offset_y) + p1->collision_min_trim;
    fix16 h1_collision_maxy = h1_collision_miny + p1->height - DELTA - p1->collision_max_trim;
    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h2 = HITTABLE_ALL[i];
        if (!h2) continue;
        if (h1 == h2) continue;
        if (h2->fixed) continue;
        if (h2->aligned) continue;
        Physics *p2 = (Physics *)h2;
        fix16 h2_collision_minx = p2->x + FIX16(p2->spr_offset_x) + p2->collision_min_trim;
        fix16 h2_collision_maxx = h2_collision_minx + p2->width - DELTA - p2->collision_max_trim;
        fix16 h2_collision_miny = p2->y + FIX16(p2->spr_offset_y) + p2->collision_min_trim;
        fix16 h2_collision_maxy = h2_collision_miny + p2->height - DELTA - p2->collision_max_trim;
        if (!(h1_collision_maxx <= h2_collision_minx
              || h2_collision_maxx <= h1_collision_minx
              || h1_collision_maxy <= h2_collision_miny
              || h2_collision_maxy <= h1_collision_miny
        )) {
            _Hittable_align_to_grid_help(h2);
        }
    }
}

void Hittable_align_to_grid(Hittable *h) {
    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h = HITTABLE_ALL[i];
        if (!h) continue;
        h->aligned = FALSE;
    }
    _Hittable_align_to_grid_help(h);
}
