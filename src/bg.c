#include "bh.h"

BG BG_INST;

void _BG_anim_to_pal(void) {
    switch (BG_INST.anim) {
        case BG_ANIM_SUNSET:
            BG_INST.tgt_pal = PAL_BG_SUNSET.data;
            break;
        case BG_ANIM_GREENS:
            BG_INST.tgt_pal = PAL_BG_GREENS.data;
            break;
        case BG_ANIM_ENERGY:
            BG_INST.tgt_pal = PAL_BG_ENERGY.data;
            break;
        case BG_ANIM_DESERT:
            BG_INST.tgt_pal = PAL_BG_DESERT.data;
            break;
        default:
            BG_INST.tgt_pal = PAL_BG_RESET.data;
            break;
    }
}

void BG_init(u16 *tile_idx) {
    VDP_drawImageEx(
        BG_B,
        &IMG_BG,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );
    *tile_idx += IMG_BG.tileset->numTile;
    BG_INST.frames_til_next = BG_FRAMES_TIL_FADE;
    BG_INST.anim = random_with_max(NUM_BG_ANIM - 1);
    _BG_anim_to_pal();
}

void BG_update(void) {
    --BG_INST.frames_til_next;
    if (BG_INST.frames_til_next > 0) return;
    PAL_fadeTo(0, 15, BG_INST.tgt_pal, 30, TRUE);
    BG_INST.anim = random_with_max(NUM_BG_ANIM - 1);
    _BG_anim_to_pal();
    BG_INST.frames_til_next = BG_FRAMES_TIL_FADE;
}

void BG_del(void) {}
