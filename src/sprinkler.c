#include "bh.h"

void _Sprinkler_fire(Sprinkler *s) {
    Physics *p = (Physics *)s;
    fix16 x = p->x;
    fix16 y = p->y;
    for (u16 theta = 0; theta < 1024; theta += SPRINKLER_SHOT_ANGLE_DIFF) {
        fix16 cos = cosFix16(theta);
        fix16 sin = sinFix16(theta);
        fix16 dx = fix16Mul(cos, DRONE_BULLET_SPEED);
        fix16 dy = fix16Mul(sin, DRONE_BULLET_SPEED);
        Bullet_init(p->board, x + (cos << 3), y + (sin << 3), dx, dy, ((Hittable *)s)->team);
    }
    SFX_incidental(SND_SAMPLE_FWUMP);
}

void _Sprinkler_update_spawn(Sprinkler *s) {
    Physics *p = (Physics *)s;
    if (p->ddx == 0 && p->ddy == 0) {
        p->dx = 0;
        p->dy = 0;
    }
    --s->frames_til_repair;
    if (s->frames_til_repair == 0) {
        s->state = DRONE_STATE_PATROL;
        SPR_setAnim(((Physics *)s)->spr, CRITTER_ANIM_IDLE);
        return;
    }
}

void _Sprinkler_update_patrol(Sprinkler *s) {
    Critter *c = (Critter *)s;
    Physics *p = (Physics *)s;

    --s->frames_til_fire;
    if (s->frames_til_fire == 0) {
        _Sprinkler_fire(s);
        SFX_incidental(SND_SAMPLE_FWUMP);
        s->frames_til_fire = SPRINKLER_FRAMES_TIL_FIRE;
    }

    --s->frames_til_decision;
    if (s->frames_til_decision == 0) {
        Hittable_align_to_grid((Hittable *)s);
        BoardGeo geo = Board_geo_at(p->board, p->x, p->y, NULL);
        Direction next_dir;
        if (geo >= BOARD_GEO_ARROW_N && geo <= BOARD_GEO_ARROW_W) {
            switch (geo) {
                case BOARD_GEO_ARROW_N:
                    next_dir = NORTH;
                    break;
                case BOARD_GEO_ARROW_E:
                    next_dir = EAST;
                    break;
                case BOARD_GEO_ARROW_S:
                    next_dir = SOUTH;
                    break;
                case BOARD_GEO_ARROW_W:
                    next_dir = WEST;
                    break;
                default:
                    next_dir = NORTH;
                    break;
            }
        } else {
            Direction options[4];
            Direction n_options = 0;

            // North
            Hittable *fixed_block = NULL;
            if (c->dir != SOUTH) {
                if (Board_geo_at(p->board, p->x, p->y - FIX16(9), &fixed_block) <= BOARD_GEO_PASSABLE) {
                    if (!fixed_block) {
                        options[n_options] = NORTH;
                        ++n_options;
                    }
                }
            }
            // EAST
            if (c->dir != WEST) {
                if (Board_geo_at(p->board, p->x + FIX16(9), p->y, &fixed_block) <= BOARD_GEO_PASSABLE) {
                    if (!fixed_block) {
                        options[n_options] = EAST;
                        ++n_options;
                    }
                }
            }
            // SOUTH
            if (c->dir != NORTH) {
                if (Board_geo_at(p->board, p->x, p->y + FIX16(9), &fixed_block) <= BOARD_GEO_PASSABLE) {
                    if (!fixed_block) {
                        options[n_options] = SOUTH;
                        ++n_options;
                    }
                }
            }
            // WEST
            if (c->dir != EAST) {
                if (Board_geo_at(p->board, p->x - FIX16(9), p->y, &fixed_block) <= BOARD_GEO_PASSABLE) {
                    if (!fixed_block) {
                        options[n_options] = WEST;
                        ++n_options;
                    }
                }
            }
            if (n_options > 0) {
                next_dir = options[random_with_max(n_options - 1)];
            } else {
                switch (c->dir) {
                    case NORTH:
                        next_dir = SOUTH;
                        break;
                    case EAST:
                        next_dir = WEST;
                        break;
                    case SOUTH:
                        next_dir = NORTH;
                        break;
                    case WEST:
                        next_dir = EAST;
                        break;
                }
            }
        }

        fix16 dx = 0;
        fix16 dy = 0;
        switch (next_dir) {
            case NORTH:
                dy = -SPRINKLER_SPEED;
                break;
            case EAST:
                dx = SPRINKLER_SPEED;
                break;
            case SOUTH:
                dy = SPRINKLER_SPEED;
                break;
            case WEST:
                dx = -SPRINKLER_SPEED;
                break;
        }
        Critter_walk(c, dx, dy, FALSE, FALSE);
        s->frames_til_decision = SPRINKLER_FRAMES_TIL_DECISION;
    }
}

bool _Sprinkler_update(Physics *p) {
    Sprinkler *s = (Sprinkler *)p;

    switch (s->state) {
        case DRONE_STATE_SPAWN:
            _Sprinkler_update_spawn(s);
            break;
        case DRONE_STATE_PATROL:
            _Sprinkler_update_patrol(s);
            break;
        default:
            break;
    }
    return FALSE;
}

bool _Sprinkler_on_hit(Hittable *h, Bullet *other) {
    Sprinkler *s = (Sprinkler *)h;

    if (s->state == DRONE_STATE_SPAWN) {
        h->hp = 4;
        return TRUE;
    }

    if (h->hp == 0) {
        h->hp = 4;
        SPR_setAnim(((Physics *)s)->spr, CRITTER_ANIM_SPAWN);
        s->state = DRONE_STATE_SPAWN;
        s->frames_til_repair = SPRINKLER_FRAMES_TIL_REPAIR; 
        Hittable_align_to_grid(h);
        return TRUE;
    }
    return FALSE;
}

Sprinkler *Sprinkler_init(Board *board, fix16 x, fix16 y) {
    Sprinkler *s = (Sprinkler *)Critter_init(sizeof(Sprinkler), board, x, y);
    s->state = DRONE_STATE_PATROL;
    s->frames_til_fire = 1 + random_with_max(SPRINKLER_FRAMES_TIL_FIRE);
    s->frames_til_decision = SPRINKLER_FRAMES_TIL_DECISION;

    Critter *c = (Critter *)s;
    c->state = CRITTER_STATE_WALKING;

    Hittable *h = (Hittable *)s;
    h->team = TEAM_ENEMY;
    h->hp = 4;
    h->on_hit = _Sprinkler_on_hit;
    h->weight = 20;
    h->explosion_priority = 40;

    Physics *p = (Physics *)s;
    p->spr_def = &SPR_SPRINKLER;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_update_callback((Physics *)s, _Sprinkler_update);
    Physics_add_sprite(p);
    SPR_setAnim(p->spr, CRITTER_ANIM_IDLE);

    return s;
}

void Sprinkler_del(Sprinkler *s) {
    Physics_del((Physics *)s);
}
