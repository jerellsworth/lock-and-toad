#include "bh.h"

void _Block_draw_tiles(Block *b) {
    Physics *p = (Physics *)b;
    u16 anim_offset;
    switch (b->geo) {
        case BOARD_GEO_TARGET:
            anim_offset = 4;
            break;
        case BOARD_GEO_SPAWNER:
            anim_offset = 8;
            break;
        default:
            anim_offset = 0;
            break;
    }
    u16 tile_idx = TILE_IDX_BLOCK + ((b->anim + anim_offset) << 2);
    VDP_fillTileMapRectInc(
        BG_A,
        TILE_ATTR_FULL(p->pal, FALSE, FALSE, FALSE, tile_idx),
        b->tile_x,
        b->tile_y,
        2,
        2
    );
}

void _Block_clear_tiles(Block *b) {
    VDP_clearTileMapRect(
        BG_A,
        b->tile_x,
        b->tile_y,
        2,
        2
    );
    u8 board_col = b->tile_x >> 1;
    u8 board_row = b->tile_y >> 1;
    Board_draw_at(((Physics *)b)->board, board_col, board_row);
}

void _Block_make_fragment(Block *b) {
    if (random_with_max(1)) return;
    if (Physics_queue_full()) return;
    PhysicsQueueRequest *r = st_calloc(1, sizeof(PhysicsQueueRequest));
    Physics *p = (Physics *)b;
    r->spr_def = &SPR_BLOCK_FRAGMENT;
    r->board = p->board;
    r->x = p->x + FIX16(8);
    r->y = p->y + FIX16(8);
    r->pal = PAL1;
    r->dx = (FIX16(random_with_max(8)) >> 2) - FIX16(1);
    r->dy = (FIX16(random_with_max(8)) >> 2) - FIX16(1);
    r->ttl = 15;
    if (((Hittable *)b)->fixed) {
        switch (b->geo) {
            case BOARD_GEO_TARGET:
                r->anim = 1;
                break;
            case BOARD_GEO_SPAWNER:
                r->anim = 2;
                break;
            default:
                break;
        }
    }
    if (!Physics_queue_add(r)) free(r); 
}

bool _Block_on_hit(Hittable *h, Bullet *other) {
    Block *b = (Block *)h;
    SFX_incidental(SND_SAMPLE_HIT_BLOCK);
    if (h->hp == (BLOCK_HP * 3) >> 2
        || h->hp == BLOCK_HP >> 1
        || h->hp == BLOCK_HP >> 2
    ) {
        Block_update_anim(b);
    }

    _Block_make_fragment(b);

    return FALSE;
}

void _Block_cleanup_board(Block *b) {
    ((Physics *)b)->board->blocks[b->tile_y >> 1][b->tile_x >> 1] = NULL;
    ((Hittable *)b)->fixed = FALSE;
}

void _Block_on_move(Hittable *h) {
    Block *b = (Block *)h;
    _Block_cleanup_board(b);
    Block_tile_to_sprite(b);
}

void _Block_del(Physics *p) {
    Block *b = (Block *)p;
    SFX_incidental(SND_SAMPLE_CRUMBLE_BLOCK);
    for (u8 i = 0; i < 8; ++i) {
        _Block_make_fragment((Block *)p);
    }
    _Block_cleanup_board(b);
    if (!p->spr) {
        _Block_clear_tiles((Block *)p);
    }
}

void _Block_on_collide(Hittable *h, Hittable *other) {
    Physics *p = (Physics *)h;
    if (other) {
        if (other->is_block) {
            SFX_incidental(SND_SAMPLE_BLOCK_HIT_BLOCK);
        }
    } else {
        SFX_incidental(SND_SAMPLE_BLOCK_HIT_BLOCK);
    }
    p->dx = 0;
    p->dy = 0;
}

void _Block_align_post_process(Hittable *h) {
    Block *b = ((Block *)h);
    Physics *p = (Physics *)h;
    h->fixed = TRUE;
    b->tile_x = (fix16ToRoundedInt(p->x) - p->spr_offset_x) >> 3;
    b->tile_y = (fix16ToRoundedInt(p->y) - p->spr_offset_y) >> 3;
    p->board->blocks[b->tile_y >> 1][b->tile_x >> 1] = (Hittable *)b;
    b->geo = Board_geo_at(p->board, p->x, p->y, NULL);
    Block_sprite_to_tile(b);
}

Block *Block_init(Board *board, fix16 x, fix16 y) {
    Block *b = (Block *)Hittable_init(sizeof(Block), board, x, y);
    b->tile_idx = TILE_IDX_BLOCK;
    Physics *p = (Physics *)b;
    p->spr_def = &SPR_BLOCK;
    p->pal = PAL1;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_del_callback(p, _Block_del);
    Hittable *h = (Hittable *)b;
    h->team = TEAM_NEUTRAL;
    h->on_hit = _Block_on_hit;
    h->on_move = _Block_on_move;
    h->on_collide = _Block_on_collide;
    h->on_stop_slide = _Block_align_post_process;
    h->hp = BLOCK_HP;
    h->is_block = TRUE;
    h->weight = 30;
    h->explosion_priority = 20;
    _Block_align_post_process(h);
    return b;
}

void Block_del(Block *b) {
    Hittable_del((Hittable *)b);
}

void Block_sprite_to_tile(Block *b) {
    Physics *p = (Physics *)b;
    if (p->spr) {
        SPR_releaseSprite(p->spr);
        p->spr = NULL;
    }
    _Block_draw_tiles(b);
}

void Block_tile_to_sprite(Block *b) {
    Physics *p = (Physics *)b;
    if (p->spr) return;
    Physics_add_sprite(p);
    SPR_setAnim(p->spr, b->anim);
    _Block_clear_tiles(b);
}

void Block_update_anim(Block *b) {
    Hittable *h = (Hittable *)b;
    if (h->hp <= BLOCK_HP >> 2) {
        b->anim = 3;
    } else if (h->hp <= BLOCK_HP >> 1) {
        b->anim = 2;
    } else if (h->hp <= (BLOCK_HP * 3) >> 2) {
        b->anim = 1;
    } else {
        b->anim = 0;
    }
    Physics *p = (Physics *)b;
    if (p->spr) {
        SPR_setAnim(p->spr, b->anim);
    } else {
        _Block_draw_tiles(b);
    }
}

