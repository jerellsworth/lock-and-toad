#ifndef BLOCK_H
#define BLOCK_H

#include "bh.h"

#define BLOCK_HP 12
#define BLOCK_MAX_FRAGMENTS 8

struct Block_s {
    Hittable h;
    u16 tile_idx;
    u8 anim;
    s16 tile_x;
    s16 tile_y;
    BoardGeo geo;
};

Block *Block_init(Board *board, fix16 x, fix16 y);
void Block_del(Block *b);

void Block_sprite_to_tile(Block *b);
void Block_tile_to_sprite(Block *b);

void Block_update_anim(Block *b);

void Block_align_to_grid(Block *b);

#endif
