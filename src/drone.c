#include "bh.h"

PlayerChar *_Drone_get_pc(void) {
    return PLAYER_ALL[0]->pc;
}

SearchResult *_Drone_find_path_to_target(Drone *d) {
    Physics *tgt = (Physics *)_Drone_get_pc();
    if (!tgt) return NULL;
    return Board_find_path_to(((Physics *)d)->board, (Physics *)d, tgt);
}

void _Drone_turn_towards_tgt(Drone *d, Hittable *h_tgt) {
    Physics *p = (Physics *)d;
    Physics *tgt = (Physics *)h_tgt;
    
    fix16 dx = tgt->x - p->x;
    fix16 dy = tgt->y - p->y;
    s16 theta = theta_add(st_atan(dy, dx), 0);
    Direction dir;

    if (theta > 512 + 128 && theta <= 768 + 128) {
        dir = NORTH;
    } else if (theta > 768 + 128 || theta <= 128) {
        dir = EAST;
    } else if (theta > 128 && theta <= 256 + 128) {
        dir = SOUTH;
    } else {
        dir = WEST;
    }
    Critter *c = (Critter *)d;
    c->dir = dir;
    Critter_walk(c, 0, 0, FALSE, TRUE);
}

Hittable *_Drone_look(Drone *d) {
    // look left, forward, and right until next wall to find a hittable with team = ALLY
    // use bullet collision logic to see if hittable exists at a point
    Direction facing = ((Critter *)d)->dir;
    Physics *p = (Physics *)d;

    Physics *tgt = (Physics *)_Drone_get_pc();
    if (!tgt) return NULL;
    fix16 dx = tgt->x - p->x;
    fix16 dy = tgt->y - p->y;
    s16 theta = theta_add(st_atan(dy, dx), 0);

    /*
    char buf[41];
    sprintf(buf, "%04d", theta);
    VDP_drawText(buf, 0, 0);
    */
    
    if (facing == NORTH && theta < 512) return NULL;
    if (facing == EAST && theta > 256 && theta < 768) return NULL;
    if (facing == SOUTH && theta > 512) return NULL;
    if (facing == WEST && (theta < 256 || theta > 768)) return NULL;
    
    if (!Board_line_of_site(p->board, p, tgt)) return NULL;
    return (Hittable *)tgt;
}

void _Drone_draw_search_result(Drone *d, SearchResult *sr) {
    Physics *p = (Physics *)d;
    fix16 x = p->x;
    fix16 y = p->y;
    for (u8 i = 0; i < sr->n_steps; ++i) {
        switch (sr->steps[i]) {
            case NORTH:
                y -= FIX16(16);
                break;
            case EAST:
                x += FIX16(16);
                break;
            case SOUTH:
                y += FIX16(16);
                break;
            case WEST:
                x -= FIX16(16);
                break;
        }

        Physics *marker = Physics_init(0, p->board, x, y);
        marker->spr_def = &SPR_BULLET_ALLY;
        marker->pal = PAL3;
        marker->ttl = DRONE_FRAMES_TIL_DECISION;
        marker->x = x;
        marker->y = y;
        marker->spr_offset_x = -4;
        marker->spr_offset_y = -4;
        Physics_add_sprite(marker);

    }
}

void _Drone_fire(Drone *d) {
    Physics *p = (Physics *)d;
    u16 theta;
    fix16 x = p->x;
    fix16 y = p->y;
    switch (((Critter *)d)->dir) {
        case NORTH:
            theta = 768;
            y -= FIX16(8);
            break;
        case EAST:
            theta = 0;
            x += FIX16(8);
            break;
        case SOUTH:
            theta = 256;
            y += FIX16(8);
            break;
        case WEST:
            theta = 512;
            x -= FIX16(8);
            break;
    }
    theta = theta_add(
        theta,
        -DRONE_FIRE_VARIATION + random_with_max(DRONE_FIRE_VARIATION << 1)
    );
    fix16 dx = fix16Mul(cosFix16(theta), DRONE_BULLET_SPEED);
    fix16 dy = fix16Mul(sinFix16(theta), DRONE_BULLET_SPEED);
    Bullet_init(p->board, x, y, dx, dy, ((Hittable *)d)->team);
    SFX_incidental(SND_SAMPLE_MINIGUN);
}

void _Drone_update_score_on_del(Physics *p) {
    ++PLAYER_ALL[0]->score;
    Round_print_score();
}

void _Drone_update_spawn(Drone *d) {
    --d->frames_til_decision;
    if (d->frames_til_decision == 0) {
        d->state = DRONE_STATE_PATROL;
        d->frames_til_decision = DRONE_FRAMES_TIL_DECISION_PATROL;
        SPR_setAnim(((Physics *)d)->spr, CRITTER_ANIM_IDLE);
        return;
    }
}

void _Drone_update_shoot(Drone *d) {
    --d->frames_til_decision;
    if (d->frames_til_decision == 0) {
        d->state = DRONE_STATE_CHASE;
        d->frames_til_decision = 1;
        d->frames_til_fire = DRONE_FRAMES_TIL_FIRE_CHASE;
        return;
    }
    --d->frames_til_fire;
    if (d->frames_til_fire == 0) {
        _Drone_fire(d);
        d->frames_til_fire = DRONE_FRAMES_TIL_FIRE_SHOOT;
    }
}

void _Drone_update_chase(Drone *d) {
    --d->frames_til_forget;
    if (d->frames_til_forget == 0) {
        if (!_Drone_look(d)) {
            d->state = DRONE_STATE_PATROL;
            d->frames_til_look = DRONE_FRAMES_TIL_LOOK;
            return;
        }
        d->frames_til_forget = DRONE_FRAMES_TIL_FORGET;
    }
    --d->frames_til_fire;
    if (d->frames_til_fire == 0) {
        Hittable *tgt = _Drone_look(d);
        if (tgt) {
            d->state = DRONE_STATE_SHOOT;
            d->frames_til_fire = 1;
            d->frames_til_decision = DRONE_FRAMES_IN_SHOOT;
            Hittable_align_to_grid((Hittable *)d);
            _Drone_turn_towards_tgt(d, tgt);
            return;
        }
        _Drone_fire(d);
        d->frames_til_fire = DRONE_FRAMES_TIL_FIRE_CHASE;
    }
    --d->frames_til_decision;
    if (d->frames_til_decision == 0) {
        Hittable_align_to_grid((Hittable *)d);
        SearchResult *sr = _Drone_find_path_to_target(d);
        if (sr) {
            //_Drone_draw_search_result(d, sr);
            if (sr->n_steps > 1) {
                fix16 dx = 0;
                fix16 dy = 0;
                switch (sr->steps[0]) {
                    case NORTH:
                        dy = -DRONE_SPEED_CHASE;
                        break;
                    case EAST:
                        dx = DRONE_SPEED_CHASE;
                        break;
                    case SOUTH:
                        dy = DRONE_SPEED_CHASE;
                        break;
                    case WEST:
                        dx = -DRONE_SPEED_CHASE;
                        break;
                }
                Critter_walk((Critter *)d, dx, dy, FALSE, FALSE);
            } else {
                Critter_walk((Critter *)d, 0, 0, FALSE, FALSE);
            }
            SearchResult_del(sr);
        } else {
            d->state = DRONE_STATE_PATROL;
            d->frames_til_look = DRONE_FRAMES_TIL_LOOK;
            return;
        }
        d->frames_til_decision = DRONE_FRAMES_TIL_DECISION;
    }

}

void _Drone_update_patrol(Drone *d) {
    Critter *c = (Critter *)d;
    Physics *p = (Physics *)d;
    Direction dir = c->dir;
    --d->frames_til_decision;
    if (d->frames_til_decision == 0) {
        Hittable_align_to_grid((Hittable *)d);
        BoardGeo geo = Board_geo_at(p->board, p->x, p->y, NULL);
        switch (geo) {
            case BOARD_GEO_ARROW_N:
                dir = NORTH;
                break;
            case BOARD_GEO_ARROW_E:
                dir = EAST;
                break;
            case BOARD_GEO_ARROW_S:
                dir = SOUTH;
                break;
            case BOARD_GEO_ARROW_W:
                dir = WEST;
                break;
            default:
                break;
        }
        d->frames_til_decision = DRONE_FRAMES_TIL_DECISION_PATROL;
    } else if (Critter_where_am_i_going(c) > BOARD_GEO_PASSABLE || ((Physics *)d)->stopped) {
        dir = dir == WEST ? NORTH : dir + 1;
        Hittable_align_to_grid((Hittable *)d);
    }
    fix16 dx = 0;
    fix16 dy = 0;
    switch (dir) {
        case NORTH:
            dy = -DRONE_SPEED;
            break;
        case EAST:
            dx = DRONE_SPEED;
            break;
        case SOUTH:
            dy = DRONE_SPEED;
            break;
        case WEST:
            dx = -DRONE_SPEED;
            break;
    }
    Critter_walk(c, dx, dy, FALSE, FALSE);
    --d->frames_til_look;
    if (d->frames_til_look == 0) {
        Hittable *tgt = _Drone_look(d);
        if (tgt) {
            d->state = DRONE_STATE_CHASE;
            d->frames_til_decision = 1;
            d->frames_til_forget = DRONE_FRAMES_TIL_FORGET;
            d->frames_til_fire = DRONE_FRAMES_TIL_FIRE_CHASE;
            return;
        }
        d->frames_til_look = DRONE_FRAMES_TIL_LOOK;
    }
}

bool _Drone_update(Physics *p) {
    Drone *d = (Drone *)p;

    if (p->stopped) {
        p->ddx = 0;
        p->dx = 0;
        p->ddy = 0;
        p->dy = 0;
        ((Hittable *)p)->kicked = FALSE;
        Hittable_align_to_grid((Hittable *)p);
    }

    if (((Hittable *)d)->kicked) {
        // shoot wildly
        --d->frames_til_fire;
        if (d->frames_til_fire == 0) {
            _Drone_fire(d);
            d->frames_til_fire = DRONE_FRAMES_TIL_FIRE_CHASE;
        }
        return FALSE;
    }

    switch (d->state) {
        case DRONE_STATE_SPAWN:
            _Drone_update_spawn(d);
            break;
        case DRONE_STATE_PATROL:
            _Drone_update_patrol(d);
            break;
        case DRONE_STATE_CHASE: 
            _Drone_update_chase(d);
            break;
        case DRONE_STATE_SHOOT:
            _Drone_update_shoot(d);
            break;
    }
    return FALSE;
}

void _Drone_del(Physics *p) {
    SFX_incidental(SND_SAMPLE_EXPLOSION);

    Physics_queue_explosion(p, PAL3);

    Drone *d = (Drone *)p;
    if (d->spawner) {
        d->spawner->drone = NULL;
    }
}

Drone *Drone_init(Board *board, fix16 x, fix16 y, bool bonus_round) {
    Drone *d = (Drone *)Critter_init(sizeof(Drone), board, x, y);
    d->frames_til_look = random_with_max(15) + 1;
    d->frames_til_decision = DRONE_FRAMES_IN_SPAWN;
    d->frames_til_forget = 1;
    d->frames_til_fire = 1;
    d->state = DRONE_STATE_SPAWN;
    d->bonus_round = bonus_round;

    Critter *c = (Critter *)d;
    c->state = CRITTER_STATE_WALKING;

    Hittable *h = (Hittable *)d;
    h->team = TEAM_ENEMY;
    h->hp = bonus_round ? 1 : 4;
    h->weight = 20;
    h->explosion_priority = 10;

    Physics *p = (Physics *)d;
    p->spr_def = &SPR_DRONE;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_del_callback(p, _Drone_del);
    if (bonus_round) {
        Physics_add_del_callback((Physics *)d, _Drone_update_score_on_del);
    }
    Physics_add_update_callback((Physics *)d, _Drone_update);
    Physics_add_sprite(p);
    SPR_setAnim(p->spr, CRITTER_ANIM_SPAWN);

    SFX_incidental(SND_SAMPLE_SPAWN);

    return d;
}

void Drone_del(Drone *d) {
    Physics_del((Physics *)d);
}
