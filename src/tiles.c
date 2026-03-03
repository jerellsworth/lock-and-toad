#include "bh.h"

u16 TILE_IDX_BLOCK;
u16 TILE_IDX_WALL;
u16 TILE_IDX_TARGET;
u16 TILE_IDX_SPAWNER;
u16 TILE_IDX_LIFE_FROG;
u16 TILE_IDX_LIFE_FROG_TONGUE;
u16 TILE_IDX_ARROW;

void Tiles_init(u16 tile_idx) {
    VDP_loadTileSet(&TLS_BLOCK, tile_idx, DMA);
    TILE_IDX_BLOCK = tile_idx;
    tile_idx += TLS_BLOCK.numTile;
    VDP_loadTileSet(&TLS_WALL, tile_idx, DMA);
    TILE_IDX_WALL = tile_idx;
    tile_idx += TLS_WALL.numTile;
    VDP_loadTileSet(&TLS_TARGET, tile_idx, DMA);
    TILE_IDX_TARGET = tile_idx;
    tile_idx += TLS_TARGET.numTile;
    VDP_loadTileSet(&TLS_SPAWNER, tile_idx, DMA);
    TILE_IDX_SPAWNER = tile_idx;
    tile_idx += TLS_SPAWNER.numTile;
    VDP_loadTileSet(&TLS_LIFE_FROG, tile_idx, DMA);
    TILE_IDX_LIFE_FROG = tile_idx;
    tile_idx += TLS_LIFE_FROG.numTile;
    VDP_loadTileSet(&TLS_LIFE_FROG_TONGUE, tile_idx, DMA);
    TILE_IDX_LIFE_FROG_TONGUE = tile_idx;
    tile_idx += TLS_LIFE_FROG_TONGUE.numTile;
    VDP_loadTileSet(&TLS_ARROW, tile_idx, DMA);
    TILE_IDX_ARROW = tile_idx;
    tile_idx += TLS_ARROW.numTile;
}
