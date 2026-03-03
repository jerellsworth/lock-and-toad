#ifndef BOARD_H
#define BOARD_H

#include "bh.h"

#define BOARD_WIDTH 20
#define BOARD_HEIGHT 16

enum BoardGeo_e {
    BOARD_GEO_FLOOR = 0,
    BOARD_GEO_TARGET = 1,
    BOARD_GEO_SPAWNER = 2,
    BOARD_GEO_ARROW_N = 3,
    BOARD_GEO_ARROW_E = 4,
    BOARD_GEO_ARROW_S = 5,
    BOARD_GEO_ARROW_W = 6,
    BOARD_GEO_PASSABLE = 10,
    BOARD_GEO_WALL = 11,
    BOARD_GEO_OOB = 12
};

struct Board_s {
    BoardGeo geo[BOARD_HEIGHT][32];    
    Hittable *blocks[BOARD_HEIGHT][32];
    bool won;
    u8 turrets;
};

Board *Board_init(const u8 *layout, const u32 len, bool bonus_round);
void Board_del(Board *b);
BoardGeo Board_geo_at_tile(Board *b, s16 x, s16 y, Hittable **fixed_block);
BoardGeo Board_geo_at(Board *b, fix16 x, fix16 y, Hittable **fixed_block);
void Board_set_geo(Board *b, u8 x, u8 y, BoardGeo geo);
void Board_draw(Board *b);
void Board_draw_at(Board *b, u8 col, u8 row);
void Board_undraw(Board *b);
SearchResult *Board_find_path_to(Board *b, Physics *from, Physics *to);
bool Board_line_of_site(Board *b, Physics *from, Physics *to);
bool Board_check_win(Board *b);

#endif
