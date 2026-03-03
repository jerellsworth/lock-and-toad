#include "bh.h"

Physics *_PHYSICS_ALL[PHYSICS_MAX_OBJECTS];
u16 _PHYSICS_UPDATES;

void Physics_all_init(void) {
    for (u16 i = 0; i < PHYSICS_MAX_OBJECTS; ++i) {
        _PHYSICS_ALL[i] = NULL;
    }
    _PHYSICS_UPDATES = 0;
}

void Physics_all_del(void) {
    bool deleted_something = TRUE;
    while (deleted_something) {
        deleted_something = FALSE;
        for (u16 i = 0; i < PHYSICS_MAX_OBJECTS; ++i) {
            Physics *p = _PHYSICS_ALL[i];
            if (!p) continue;
            Physics_del(p);
            deleted_something = TRUE;
        }
    }
}

Physics *Physics_init(u16 size, Board *board, fix16 x, fix16 y) {
    u16 id = 0;
    for (; id < PHYSICS_MAX_OBJECTS; ++id) {
        if (!_PHYSICS_ALL[id]) {
            Physics *p = st_calloc(1, max(size, sizeof(Physics)));
            p->board = board;
            p->x = x;
            p->y = y;
            p->ttl = -1;
            p->phys_id = id;
            _PHYSICS_ALL[id] = p;
            return p;
        }
    }
    return NULL;
}

void Physics_del(Physics *p) {
    for (u8 i = 0; i < p->num_del_callbacks; ++i) {
        p->del[i](p);
    }
    if (p->spr) {
        SPR_releaseSprite(p->spr);
    }
    _PHYSICS_ALL[p->phys_id] = NULL;
    free(p);
}

bool _Physics_fix_block_pc_oopsies(Hittable *h1, Hittable *h2) {
    PlayerChar *pc;
    if (h1->is_block) {
        pc = (PlayerChar *)h2;
    } else {
        pc = (PlayerChar *)h1;
    }
    
    // Try to move pc one block back
    // Note that pc is already aligned, so moving by 16
    // will keep it aligned
    fix16 x = ((Physics *)pc)->x;
    fix16 y = ((Physics *)pc)->y;
    switch (((Critter *)pc)->dir) {
        case NORTH:
            y += FIX16(16);
            break;
        case EAST:
            x -= FIX16(16);
            break;
        case SOUTH:
            y -= FIX16(16);
            break;
        case WEST:
            x += FIX16(16);
            break;
    }
    Hittable *fixed_block;
    if (Board_geo_at(((Physics *)pc)->board, x, y, &fixed_block) <= BOARD_GEO_PASSABLE) {
        if (!fixed_block) {
            ((Physics *)pc)->x = x;
            ((Physics *)pc)->y = y;
            return TRUE;
        }
    }

    y = ((Physics *)pc)->y + FIX16(16);
    x = ((Physics *)pc)->x;
    if (Board_geo_at(((Physics *)pc)->board, x, y, &fixed_block) <= BOARD_GEO_PASSABLE) {
        if (!fixed_block) {
            ((Physics *)pc)->x = x;
            ((Physics *)pc)->y = y;
            return TRUE;
        }
    }

    y = ((Physics *)pc)->y; 
    x = ((Physics *)pc)->x - FIX16(16);;
    if (Board_geo_at(((Physics *)pc)->board, x, y, &fixed_block) <= BOARD_GEO_PASSABLE) {
        if (!fixed_block) {
            ((Physics *)pc)->x = x;
            ((Physics *)pc)->y = y;
            return TRUE;
        }
    }
    
    y = ((Physics *)pc)->y;
    x = ((Physics *)pc)->x + FIX16(16);
    if (Board_geo_at(((Physics *)pc)->board, x, y, &fixed_block) <= BOARD_GEO_PASSABLE) {
        if (!fixed_block) {
            ((Physics *)pc)->x = x;
            ((Physics *)pc)->y = y;
            return TRUE;
        }
    }
    
    y = ((Physics *)pc)->y - FIX16(16);
    x = ((Physics *)pc)->x;
    if (Board_geo_at(((Physics *)pc)->board, x, y, &fixed_block) <= BOARD_GEO_PASSABLE) {
        if (!fixed_block) {
            ((Physics *)pc)->x = x;
            ((Physics *)pc)->y = y;
            return TRUE;
        }
    }
    
    // no open spaces. Give up and destroy the block
    return FALSE;  
    // BTW, we're not thoroughly checking collision against other hittables here.
    // Usually, that means that the player might get thrown into a drone, which
    // means the drone will die in the next cleanup, which is fine.
    // We'll have to revisit if it ends up being a problem in practice
}

void _Physics_fix_oopsies(void) {
    // Collisions are impossible, but when they happen anyway...
    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h1 = HITTABLE_ALL[i];
        if (!h1) continue;
        Physics *p1 = (Physics *)h1;
        fix16 p1_minx = p1->x + FIX16(p1->spr_offset_x) + p1->collision_min_trim;
        fix16 p1_maxx = p1_minx + p1->width - DELTA - p1->collision_max_trim;
        fix16 p1_miny = p1->y + FIX16(p1->spr_offset_y) + p1->collision_min_trim;
        fix16 p1_maxy = p1_miny + p1->width - DELTA - p1->collision_max_trim;
        for (u16 j = i + 1; j < HITTABLE_MAX_OBJECTS; ++j) {
            Hittable *h2 = HITTABLE_ALL[j];
            if (!h2) continue;
            Physics *p2 = (Physics *)h2;
            fix16 p2_minx = p2->x + FIX16(p2->spr_offset_x) + p2->collision_min_trim;
            fix16 p2_maxx = p2_minx + p2->width - DELTA - p2->collision_max_trim;
            fix16 p2_miny = p2->y + FIX16(p2->spr_offset_y) + p2->collision_min_trim;
            fix16 p2_maxy = p2_miny + p2->width - DELTA - p2->collision_max_trim;

            if (!(p1_maxx < p2_minx
                  || p2_maxx < p1_minx
                  || p1_maxy < p2_miny
                  || p2_maxy < p1_miny
            )) { 
                // if hittables are colliding, nudge them apart and then align to grid
                /*
                fix16 dx = p2->x - p1->x;
                fix16 dy = p2->y - p1->y;
                fix16 nudge_x;
                fix16 nudge_y;
                normalize(dx, dy, FIX16(4), &nudge_x, &nudge_y);
                p1->x -= nudge_x;
                p1->y -= nudge_y;
                p2->x += nudge_x;
                p2->y += nudge_y;
                Hittable_align_to_grid(h1);
                */

                // TODO check if in a wall?
                
                // if there's still stuck together, destroy one of them
                p1_minx = p1->x + FIX16(p1->spr_offset_x) + p1->collision_min_trim;
                p1_maxx = p1_minx + p1->width - DELTA - p1->collision_max_trim;
                p1_miny = p1->y + FIX16(p1->spr_offset_y) + p1->collision_min_trim;
                p1_maxy = p1_miny + p1->width - DELTA - p1->collision_max_trim;
                p2_minx = p2->x + FIX16(p2->spr_offset_x) + p2->collision_min_trim;
                p2_maxx = p2_minx + p2->width - DELTA - p2->collision_max_trim;
                p2_miny = p2->y + FIX16(p2->spr_offset_y) + p2->collision_min_trim;
                p2_maxy = p2_miny + p2->width - DELTA - p2->collision_max_trim;
                if (!(p1_maxx < p2_minx
                      || p2_maxx < p1_minx
                      || p1_maxy < p2_miny
                      || p2_maxy < p1_miny
                )) {
                    // one last attempt to save a block if colliding with
                    // player_char
                    if ((h2->is_player_char) || (h1->is_player_char)) {
                        if (_Physics_fix_block_pc_oopsies(h1, h2)) {
                            continue;
                        }
                    }
                    if (h1->explosion_priority < h2->explosion_priority) {
                        Hittable_del(h1);
                    } else {
                        Hittable_del(h2);
                    }
                }
            }
        }
    }
}

bool _Physics_pre_update(Physics *p) {
    if (p->ttl == 0) {
        Physics_del(p);
        return TRUE;
    } else if (p->ttl > 0) {
        --p->ttl;
    }

    for (u8 i = 0; i < p->num_update_callbacks; ++i) {
        if(p->update[i](p)) return TRUE;
    }
    p->stopped = FALSE;

    return FALSE;
}

void _Physics_calc_next(Physics *p) {
    if (p->frames_frozen > 0) {
        --p->frames_frozen;
        p->next_dx = 0;
        p->next_dy = 0;
        p->next_x = p->x;
        p->next_y = p->y;
    } else {
        p->next_dx = p->dx + p->ddx;
        p->next_dy = p->dy + p->ddy;
        p->next_x = p->x + p->next_dx;
        p->next_y = p->y + p->next_dy;
    }

}

void _Physics_move(Physics *p) {
    p->dx = p->next_dx;
    p->dy = p->next_dy;
    p->x = p->next_x;
    p->y = p->next_y;

    if (p->spr) {
        SPR_setPosition(
            p->spr,
            fix16ToRoundedInt(p->x) + p->spr_offset_x,
            fix16ToRoundedInt(p->y) + p->spr_offset_y
        );
    }
}

void Physics_all_update(void) {
    bool handled[PHYSICS_MAX_OBJECTS];
    ++_PHYSICS_UPDATES;
    if (!(_PHYSICS_UPDATES & 63)) _Physics_fix_oopsies();
    for (u16 i = 0; i < PHYSICS_MAX_OBJECTS; ++i) {
        Physics *p = _PHYSICS_ALL[i];
        if (p) {
            handled[i] = _Physics_pre_update(p);
        } else {
            handled[i] = TRUE;
        }
    }
    for (u16 i = 0; i < PHYSICS_MAX_OBJECTS; ++i) {
        Physics *p = _PHYSICS_ALL[i];
        if (!p) continue;
        _Physics_calc_next(p);
    }
    Hittable *ll_active_hitable = NULL;;
    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h = HITTABLE_ALL[i];
        if (!h) continue;
        h->colliding_with = NULL;
        Physics *p = (Physics *)h;
        p->collision_minx = p->next_x + FIX16(p->spr_offset_x) + p->collision_min_trim;
        p->collision_maxx = p->collision_minx + p->width - DELTA - p->collision_max_trim;
        p->collision_miny = p->next_y + FIX16(p->spr_offset_y) + p->collision_min_trim;
        p->collision_maxy = p->collision_miny + p->height - DELTA - p->collision_max_trim;
        if (h->fixed) continue;
        h->_next = NULL;
        if (!ll_active_hitable) {
            ll_active_hitable = h;
            continue;
        }
        if (p->x < ((Physics *)ll_active_hitable)->x) {
            h->_next = ll_active_hitable;
            ll_active_hitable = h;
            continue;
        }
        Hittable *h_ptr = ll_active_hitable;
        while (TRUE) {
            if (!(h_ptr->_next)) {
                h_ptr->_next = h;
                h->_next = NULL;
                break;
            }
            if (((Physics *)h_ptr->_next)->x > p->x) {
                h->_next = h_ptr->_next;
                h_ptr->_next = h;
                break;
            }
            h_ptr = h_ptr->_next;
        }
    }
    // Collide Bullet x Hittable
    for (u16 bullet_team = TEAM_PLAYER; bullet_team < NUM_TEAMS; ++bullet_team) {
        for (u16 bullet_idx = 0; bullet_idx < BULLET_MAX_PER_TEAM; ++bullet_idx) {
            Bullet *b = BULLETS_ALL[bullet_team][bullet_idx];
            if (!b) continue;
            Physics *pb = (Physics *)b;
            if (pb->ttl & 1) continue;
            Hittable *fixed_block = NULL;
            if (Board_geo_at(pb->board, pb->next_x, pb->next_y, &fixed_block) > BOARD_GEO_PASSABLE) {
                SFX_incidental(SND_SAMPLE_PING);
                Bullet_del(b);
                continue;
            }
            bool deleted;
            if (fixed_block && b->team != fixed_block->team) {
                Bullet_hit_effect(b, fixed_block);
                Hittable_get_hit(fixed_block, b, &deleted);
                Bullet_del(b);
                continue;
            }

            Hittable *h = ll_active_hitable;
            Hittable *prev = NULL;
            while (h) {

                Physics *ph = (Physics *)h;
                if (pb->next_x > ph->collision_maxx) {
                    prev = h;
                    h = h->_next;
                    continue;
                }
                if (pb->next_x < ph->collision_minx - FIX16(3)) {
                    // TODO I have no idea why we need to make this adjustment
                    // but it turns out to be correct :D
                    break;
                }
                if (b->team == h->team) {
                    prev = h;
                    h = h->_next;
                    continue;
                }
                if (pb->next_y < ph->collision_miny
                    || pb->next_y > ph->collision_maxy
                ) {
                    prev = h;
                    h = h->_next;
                    continue;
                }
                Hittable *next = h->_next;
                Bullet_hit_effect(b, h);
                Hittable_get_hit(h, b, &deleted);
                if (deleted) {
                    if (prev) {
                        prev->_next = next;
                    } else {
                        ll_active_hitable = next;
                    }
                }
                Bullet_del(b);
                break;
            }
        }
    }
    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        Hittable *h1 = HITTABLE_ALL[i];
        if (!h1) continue;
        Physics *p1 = (Physics *)h1;
        fix16 maxx = p1->collision_maxx;
        fix16 maxy = p1->collision_maxy;
        fix16 minx = p1->collision_minx;
        fix16 miny = p1->collision_miny;
        s16 min_row = fix16ToInt(miny) >> 4;
        s16 min_col = fix16ToInt(minx) >> 4;
        s16 max_row = fix16ToInt(maxy) >> 4;
        s16 max_col = fix16ToInt(maxx) >> 4;
        if (!h1->fixed) {
            if (Board_geo_at_tile(p1->board, min_col, min_row, NULL) > BOARD_GEO_PASSABLE
                || Board_geo_at_tile(p1->board, min_col, max_row, NULL) > BOARD_GEO_PASSABLE
                || Board_geo_at_tile(p1->board, max_col, min_row, NULL) > BOARD_GEO_PASSABLE
                || Board_geo_at_tile(p1->board, max_col, max_row, NULL) > BOARD_GEO_PASSABLE
            ) {
                if (h1->on_collide) {
                    h1->on_collide(h1, NULL);
                }
                p1->stopped = TRUE;
                handled[p1->phys_id] = TRUE;
                continue;
            }
        }
        Hittable *h2 = ll_active_hitable;
        //continue; // TODO dbg
        while (h2) {
            Physics *p2 = (Physics *)h2;
            if (p1->collision_minx > p2->collision_maxx) {
                h2 = h2->_next;
                continue;
            }
            if (p1->collision_maxx < p2->collision_minx) {
                break;
            }
            if (h1 == h2) {
                h2 = h2->_next;
                continue;
            }
            if (!(p1->collision_maxy <  p2->collision_miny
                  || p2->collision_maxy <  p1->collision_miny
            )) {
                h1->colliding_with = h2;
                h2->colliding_with = h1;

                /*
                if (h1->weight > h2->weight) {
                    p2->stopped = TRUE;
                    handled[p2->phys_id] = TRUE;
                } else if (h1->weight < h2->weight) {
                    p1->stopped = TRUE;
                    handled[p1->phys_id] = TRUE;
                } else {
                    p1->stopped = TRUE;
                    p2->stopped = TRUE;
                    handled[p1->phys_id] = TRUE;
                    handled[p2->phys_id] = TRUE;
                }
                */
                p1->stopped = TRUE;
                p2->stopped = TRUE;
                handled[p1->phys_id] = TRUE;
                handled[p2->phys_id] = TRUE;

                if (h1->on_collide) {
                    h1->on_collide(h1, h2);
                }
                if (h2->on_collide) {
                    h2->on_collide(h2, h1);
                }
            }
            h2 = h2->_next;
        }
    }
    for (u16 i = 0; i < PHYSICS_MAX_OBJECTS; ++i) {
        Physics *p = _PHYSICS_ALL[i];
        if (!p) continue;
        if (handled[i]) continue;
        _Physics_move(p);
    }
}


void Physics_add_sprite(Physics *p) {
    if (p->spr) return;
    p->spr = SPR_addSpriteSafe(
        p->spr_def,
        fix16ToRoundedInt(p->x) + p->spr_offset_x,
        fix16ToRoundedInt(p->y) + p->spr_offset_y,
        TILE_ATTR(p->pal, FALSE, FALSE, FALSE)
    );
}

bool Physics_add_update_callback(Physics *p, PhysicsUpdate cb) {
    if (p->num_update_callbacks >= PHYSICS_MAX_CALLBACKS) return FALSE;
    p->update[p->num_update_callbacks] = cb;
    ++p->num_update_callbacks;
    return TRUE;
}

bool Physics_add_del_callback(Physics *p, PhysicsDel cb) {
    if (p->num_del_callbacks >= PHYSICS_MAX_CALLBACKS) return FALSE;;
    p->del[p->num_del_callbacks] = cb;
    ++p->num_del_callbacks;
    return TRUE;
}

PhysicsUpdate Physics_pop_update_callback(Physics *p) {
    if (p->num_update_callbacks == 0) return NULL;
    --p->num_update_callbacks;
    return p->update[p->num_update_callbacks];
}
