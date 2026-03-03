#include "bh.h"

void _Board_draw_message(const u8 *layout, const u32 len, u8 row, u32 *i) {
    char buf[41]; 
    u8 str_len = 0;
    u8 newline_idx = *i;
    while (TRUE) {
        char c = layout[newline_idx];
        if (c == '\n') break;
        ++newline_idx;
        ++str_len;
        if (str_len >= 40) break;
        if (newline_idx >= len) break;
    }
    memcpy(buf, layout + (*i), str_len);
    buf[str_len] = '\0';
    VDP_drawText(buf, 20 - (str_len >> 1), row << 1);
    *i = newline_idx;
}

Board *Board_init(const u8 *layout, const u32 len, bool bonus_round) {
    Board *b = st_calloc(1, sizeof(Board));
    b->won = FALSE;
    if (!layout) return b;
    u8 r = 0;
    u8 c = 0;
    for (u32 i = 0; i < len; ++i) {
        u8 obj = layout[i];
        if (obj == '\n') {
            ++r;
            c = 0;
            if (r >= 14) return b;
            continue;
        }
        if (c >= 20) {
            ++c;
            continue;
        }
        switch (obj) {
            case '#':
                Board_set_geo(b, c, r, BOARD_GEO_WALL);
                break;
            case 'd':
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                Drone_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8), FALSE);
                break;
            case 's':
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                Sprinkler_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8));
                break;
            case 'c':
                Board_set_geo(b, c, r, BOARD_GEO_SPAWNER);
                Spawner_init(b, c, r, bonus_round);
                Chaingun_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8));
                break;
            case 't':
                Board_set_geo(b, c, r, BOARD_GEO_SPAWNER);
                Spawner_init(b, c, r, bonus_round);
                Turret_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8));
                break;
            case 'b':
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                BossHead_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8));
                break;
            case 'D':
                Board_set_geo(b, c, r, BOARD_GEO_SPAWNER);
                Spawner_init(b, c, r, bonus_round);
                break;
            case '$':
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                Block_init(b, FIX16(16 * c), FIX16(16 * r));
                break;
            case '.':
                Board_set_geo(b, c, r, BOARD_GEO_TARGET);
                break;
            case '^':
                Board_set_geo(b, c, r, BOARD_GEO_ARROW_N);
                break;
            case '>':
                Board_set_geo(b, c, r, BOARD_GEO_ARROW_E);
                break;
            case 'v':
                Board_set_geo(b, c, r, BOARD_GEO_ARROW_S);
                break;
            case '<':
                Board_set_geo(b, c, r, BOARD_GEO_ARROW_W);
                break;
            case '@':
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                PlayerChar *pc = PlayerChar_init(b, FIX16(16 * c + 8), FIX16(16 * r + 8));
                Player_set_pc(PLAYER_ALL[0], pc);
                break;
            case '/':
                ++i;
                _Board_draw_message(layout, len, r, &i);
                break;
            default:
                Board_set_geo(b, c, r, BOARD_GEO_FLOOR);
                break;
        }
        ++c;
    }
    return b;
}

void Board_del(Board *b) {
    free(b);
}

BoardGeo Board_geo_at_tile(Board *b, s16 col, s16 row, Hittable **fixed_block) {
    if (col < 0 || row < 0 || col >= 20 || row >= 14) {
        if (fixed_block) *fixed_block = NULL;
        return BOARD_GEO_OOB;
    }
    if (fixed_block) *fixed_block = b->blocks[row][col];
    return b->geo[row][col];
}

BoardGeo Board_geo_at(Board *b, fix16 x, fix16 y, Hittable **fixed_block) {
    s16 row = fix16ToInt(y) >> 4;
    s16 col = fix16ToInt(x) >> 4;
    return Board_geo_at_tile(b, col, row, fixed_block);
}

void Board_set_geo(Board *b, u8 x, u8 y, BoardGeo g) {
    if (x >= BOARD_WIDTH || y >= BOARD_HEIGHT) return;
    b->geo[y][x] = g;
}

void Board_draw_at(Board *b, u8 c, u8 r) {
    BoardGeo g = b->geo[r][c];
    u16 tile_idx;
    switch (g) {
        case BOARD_GEO_WALL:
            tile_idx = TILE_IDX_WALL;
            break;
        case BOARD_GEO_TARGET:
            tile_idx = TILE_IDX_TARGET;
            break;
        case BOARD_GEO_SPAWNER:
            tile_idx = TILE_IDX_SPAWNER;
            break;
        case BOARD_GEO_ARROW_N:
            tile_idx = TILE_IDX_ARROW;
            break;
        case BOARD_GEO_ARROW_E:
            tile_idx = TILE_IDX_ARROW + 4;
            break;
        case BOARD_GEO_ARROW_S:
            tile_idx = TILE_IDX_ARROW + 8;
            break;
        case BOARD_GEO_ARROW_W:
            tile_idx = TILE_IDX_ARROW + 12;
            break;
        default:
            return;
    }
    VDP_fillTileMapRectInc(
        BG_A,
        TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, tile_idx),
        c << 1,
        r << 1,
        2,
        2
    );
}

void Board_draw(Board *b) {
    for (u8 r = 0; r < BOARD_HEIGHT; ++r) {
        for (u8 c = 0; c < BOARD_WIDTH; ++c) {
            Board_draw_at(b, c, r);
        }
    }
}

void Board_undraw(Board *b) {
    for (u8 r = 0; r < BOARD_HEIGHT; ++r) {
        for (u8 c = 0; c < BOARD_WIDTH; ++c) {
            BoardGeo g = b->geo[r][c];
            if (g == BOARD_GEO_WALL) {
                VDP_clearTileMapRect(
                    BG_A,
                    c << 1,
                    r << 1,
                    2,
                    2
                );
            }
        }
    }
}

SearchResult *Board_find_path_to(Board *b, Physics *from, Physics *to) {
    u8 from_row = fix16ToInt(from->y >> 4);
    u8 from_col = fix16ToInt(from->x >> 4);
    u8 to_row = fix16ToInt(to->y >> 4);
    u8 to_col = fix16ToInt(to->x >> 4);
    u8 grid[BOARD_HEIGHT][BOARD_WIDTH];

    for (u8 r = 0; r < BOARD_HEIGHT; ++r) {
        for (u8 c = 0; c < BOARD_WIDTH; ++c) {
            u8 grid_cell = 0;
            if (b->geo[r][c] > BOARD_GEO_PASSABLE) {
                grid_cell = 1;
            } else if(b->blocks[r][c]) {
                grid_cell = 1;
            }
            grid[r][c] = grid_cell;
        }
    }
    return search(
        grid,
        BOARD_WIDTH,
        BOARD_HEIGHT,
        from_col,
        from_row,
        to_col,
        to_row
    );
}

bool Board_line_of_site(Board *b, Physics *from, Physics *to) {
    fix16 dx = to->x - from->x;
    fix16 dy = to->y - from->y;

    fix16 norm_dx;
    fix16 norm_dy;
    normalize(dx, dy, FIX16(8), &norm_dx, &norm_dy);
    if (norm_dx == 0 && norm_dy == 0) {
        // normalize failed. Just assume no line of site
        return FALSE;
    }
    fix16 x = from->x + norm_dx;
    fix16 y = from->y + norm_dy;
    u16 iter = 0;
    while (
        sgn(to->x - x) == sgn(dx)
        && sgn(to->y - y) == sgn(dy)
    ) {

        if (iter >= 64) {
            return FALSE;
        }

        /*
        Physics *marker = Physics_init(0, b, x, y);
        marker->spr_def = &SPR_BULLET_ALLY;
        marker->pal = PAL3;
        marker->ttl = DRONE_FRAMES_TIL_DECISION;
        marker->x = x;
        marker->y = y;
        marker->spr_offset_x = -4;
        marker->spr_offset_y = -4;
        Physics_add_sprite(marker);
        */

        Hittable *fixed_block = NULL;
        BoardGeo geo = Board_geo_at(b, x, y, &fixed_block);
        if (fixed_block) return FALSE;
        if (geo > BOARD_GEO_PASSABLE) return FALSE;
        x += norm_dx;
        y += norm_dy;
        ++iter;
    }
    
    fix16 new_dx = to->x - x;
    fix16 new_dy = to->y - y;
    if (abs(new_dx) + abs(new_dy) > FIX16(8)) {
        // something weird numerical thing happened. Assume no line of signt
        return FALSE;
    }

    return TRUE;
}

bool Board_check_win(Board *b) {
    for (u8 r = 0; r < BOARD_HEIGHT; ++r) {
        for (u8 c = 0; c < BOARD_WIDTH; ++c) {
            if (b->geo[r][c] != BOARD_GEO_TARGET) continue;
            if (!(b->blocks[r][c])) return FALSE; 
        }
    }
    b->won = TRUE;
    return TRUE;
}
