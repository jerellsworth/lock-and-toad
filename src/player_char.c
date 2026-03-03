#include "bh.h"

bool PLAYER_CHAR_INVINCIBILITY = FALSE;

void _PlayerChar_draw_tongue(PlayerChar *pc) {
    u16 hp = ((Hittable *)pc)->hp;
    u8 hp_bar_tiles = PLAYER_CHAR_MAX_HP << 1;
    u8 leftmost_col = 38 - hp_bar_tiles;
    u8 hp_filled_tiles = hp << 1;
    u8 hp_empty_tiles = hp_bar_tiles - hp_filled_tiles;
    VDP_clearTileMapRect(
        BG_A,
        leftmost_col,
        26,
        hp_empty_tiles,
        1
        );
    u8 life_col = 38 - hp_filled_tiles;
    VDP_fillTileMapRect(
        BG_A,
        TILE_ATTR_FULL(((Physics *)pc)->pal, FALSE, FALSE, FALSE, TILE_IDX_LIFE_FROG_TONGUE),
        life_col,
        26,
        hp_filled_tiles,
        1
        );
    if (hp == 0) {
        VDP_fillTileMapRectInc(
            BG_A,
            TILE_ATTR_FULL(((Physics *)pc)->pal, FALSE, FALSE, FALSE, TILE_IDX_LIFE_FROG + 4),
            38,
            26,
            2,
            2
        );
    }
}

bool _PlayerChar_on_hit(Hittable *h, Bullet *other) {

    if (PLAYER_CHAR_INVINCIBILITY && h->hp < 4) h->hp = 4;

    if (h->hp > 0 && (!Physics_queue_full())) {
        PhysicsQueueRequest *r = st_calloc(1, sizeof(PhysicsQueueRequest));
        Physics *p = (Physics *)h;
        r->spr_def = &SPR_LIFE_FROG_EYE_BULGE;
        r->board = p->board;
        r->x = FIX16(310);
        r->y = FIX16(212);
        r->pal = PAL2;
        r->ttl = 15;
        if (!Physics_queue_add(r)) free(r); 
    }
    _PlayerChar_draw_tongue((PlayerChar *)h);
    return FALSE;
}

void _PlayerChar_on_del(Physics *p) {
    SFX_incidental(SND_SAMPLE_FROG_DIE);

    Physics_queue_explosion(p, PAL2);

    PlayerChar *pc = (PlayerChar *)p;
    if (pc->player) pc->player->pc = NULL;
}

bool _PlayerChar_update_shooting(Physics *p) {
    Critter *c = (Critter *)p;
    if (c->frames_in_state >= PLAYER_CHAR_SHOOT_FRAMES) {
        c->frames_in_state = 0;
        Physics_pop_update_callback(p);
        c->state = CRITTER_STATE_WALKING;
        Critter_walk(c, 0, 0, FALSE, FALSE);
        return FALSE;
    }
    if (c->frames_in_state == 0) {
        // shoot right
        fix16 x, y, dx, dy;
        switch (c->dir) {
            case NORTH:
                x = p->x + FIX16(7);        
                y = p->y - FIX16(7);
                dx = 0;
                dy = -PLAYER_CHAR_BULLET_SPEED;
                break;
            case EAST:
                x = p->x + FIX16(7);
                y = p->y + FIX16(7);
                dx = PLAYER_CHAR_BULLET_SPEED;
                dy = 0;
                break;
            case SOUTH:
                x = p->x - FIX16(7);
                y = p->y + FIX16(7);
                dx = 0;
                dy = PLAYER_CHAR_BULLET_SPEED;
                break;
            case WEST:
                x = p->x - FIX16(7);
                y = p->y - FIX16(7);
                dx = -PLAYER_CHAR_BULLET_SPEED;
                dy = 0;
                break;
        }
        SFX_incidental(SND_SAMPLE_PISTOL);
        Bullet_init(p->board, x, y, dx, dy, TEAM_PLAYER);
    } else if (c->frames_in_state == PLAYER_CHAR_SHOOT_FRAMES >> 1) {
        // shoot left
        fix16 x, y, dx, dy;
        switch (c->dir) {
            case NORTH:
                x = p->x - FIX16(7);        
                y = p->y - FIX16(7);
                dx = 0;
                dy = -PLAYER_CHAR_BULLET_SPEED;
                break;
            case EAST:
                x = p->x + FIX16(7);
                y = p->y - FIX16(7);
                dx = PLAYER_CHAR_BULLET_SPEED;
                dy = 0;
                break;
            case SOUTH:
                x = p->x + FIX16(7);
                y = p->y + FIX16(7);
                dx = 0;
                dy = PLAYER_CHAR_BULLET_SPEED;
                break;
            case WEST:
                x = p->x - FIX16(7);
                y = p->y + FIX16(7);
                dx = -PLAYER_CHAR_BULLET_SPEED;
                dy = 0;
                break;
        }
        SFX_incidental(SND_SAMPLE_PISTOL);
        Bullet_init(p->board, x, y, dx, dy, TEAM_PLAYER);
    }
    ++c->frames_in_state;
    return TRUE;
}

bool _PlayerChar_update_kicking(Physics *p) {
    Critter *c = (Critter *)p;
    ++c->frames_in_state;
    if (c->frames_in_state >= PLAYER_CHAR_KICK_FRAMES + 1) {
        c->frames_in_state = 0;
        Physics_pop_update_callback(p);
        c->state = CRITTER_STATE_WALKING;
        Critter_walk(c, 0, 0, FALSE, FALSE);
        return FALSE;
    }
    if (c->frames_in_state == PLAYER_CHAR_KICK_ACTION_FRAME + 1) {
        fix16 x = p->x;
        fix16 y = p->y;
        switch (c->dir) {
            case NORTH:
                y -= FIX16(10);
                x += FIX16(3);
                break;
            case EAST:
                x += FIX16(10);
                y += FIX16(3);
                break;
            case SOUTH:
                y += FIX16(10);
                x -= FIX16(3);
                break;
            case WEST:
                x -= FIX16(10);
                y -= FIX16(3);
                break;
        }
        Hittable *h = Hittable_get_at(x, y);
        if (!h) return TRUE;
        SFX_incidental(SND_SAMPLE_KICK_BLOCK);
        Hittable_get_kicked(h, c->dir, HITTABLE_KICK_VELOCITY);
    }
    return TRUE;
}

bool _PlayerChar_update_pushing(Physics *p) {
    Hittable *h = (Hittable *)p; 
    Critter *c = (Critter *)p;
    PlayerChar *pc = (PlayerChar *)p;
    if (c->state != CRITTER_STATE_WALKING
        || (!h->colliding_with)
        || pc->strafing
    ) {
        pc->push_frames = 0;
        pc->pushing = NULL;
        return FALSE;
    }
    if (h->colliding_with != pc->pushing) {
        pc->pushing = h->colliding_with;
        pc->push_frames = 0;
        return FALSE;
    }
    if (pc->push_frames >= PLAYER_CHAR_PUSH_FRAMES) {
        p->frames_frozen = 10;
        SFX_incidental(SND_SAMPLE_SLIDE_BLOCK);
        Hittable_get_kicked(pc->pushing, c->dir, HITTABLE_PUSH_VELOCITY);
        pc->push_frames = 0;
        pc->pushing = NULL;
        return FALSE;
    }
    ++pc->push_frames;
    return FALSE;
}

PlayerChar *PlayerChar_init(Board *board, fix16 x, fix16 y) {
    PlayerChar *pc = (PlayerChar *)Critter_init(sizeof(PlayerChar), board, x, y);
    Hittable *h = (Hittable *)pc;
    h->is_player_char = TRUE;
    h->team = TEAM_PLAYER;
    h->hp = PLAYER_CHAR_MAX_HP;
    h->on_hit = _PlayerChar_on_hit;
    h->weight = 10;
    h->explosion_priority = 30;
    Physics *p = (Physics *)pc;
    p->spr_def = &SPR_FROG;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    p->collision_min_trim = CRITTER_COLLISION_TRIM;
    p->collision_max_trim = CRITTER_COLLISION_TRIM + FIX16(4);
    Physics_add_update_callback(p, _PlayerChar_update_pushing);
    Physics_add_del_callback(p, _PlayerChar_on_del);
    Physics_add_sprite(p);

    
    VDP_clearTileMapRect(
        BG_B,
        38 - (PLAYER_CHAR_MAX_HP << 1),
        26,
        (PLAYER_CHAR_MAX_HP << 1) + 2,
        2);
    VDP_fillTileMapRectInc(
        BG_A,
        TILE_ATTR_FULL(p->pal, FALSE, FALSE, FALSE, TILE_IDX_LIFE_FROG),
        38,
        26,
        2,
        2
    );
    _PlayerChar_draw_tongue(pc);

    return pc;
}

void PlayerChar_del(PlayerChar *pc) {
    Critter_del((Critter *)pc);
}

bool PlayerChar_shoot(PlayerChar *pc) {
    Critter *c = (Critter *)pc;
    Physics *p = (Physics *)pc;
    if (c->state == CRITTER_STATE_SHOOTING) {
        if (c->frames_in_state >= PLAYER_CHAR_SHOOT_FRAMES - 1) {
            c->frames_in_state = 0;
        }
        return TRUE;
    }
    if (c->state != CRITTER_STATE_WALKING) {
        return FALSE;
    }
    c->state = CRITTER_STATE_SHOOTING;
    c->frames_in_state = 0;
    Physics_add_update_callback(p, _PlayerChar_update_shooting);
    c->anim = CRITTER_ANIM_SHOOT;
    SPR_setAnim(
        p->spr,
        c->dir * CRITTER_N_ANIMS + CRITTER_ANIM_SHOOT
        );
    return TRUE;
}

bool PlayerChar_kick(PlayerChar *pc) {
    Critter *c = (Critter *)pc;
    Physics *p = (Physics *)pc;
    if (c->state != CRITTER_STATE_WALKING) {
        return FALSE;
    }

    c->state = CRITTER_STATE_KICKING;
    c->frames_in_state = 0;
    Physics_add_update_callback(p, _PlayerChar_update_kicking);
    c->anim = CRITTER_ANIM_KICK;
    SPR_setAnim(
        p->spr,
        c->dir * CRITTER_N_ANIMS + CRITTER_ANIM_KICK
        );
    return TRUE;
}

void PlayerChar_align_to_grid(PlayerChar *pc) {
    if (((Critter *)pc)->state != CRITTER_STATE_WALKING){
        return;
    }
    Hittable_align_to_grid((Hittable *)pc);
}
