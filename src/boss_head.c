#include "bh.h"

bool _BossHead_update(Physics *p) {
    if (p->board->turrets == 0) {
        Physics_del(p);
        return TRUE;
    }
    return FALSE;
}

void _BossHead_del(Physics *p) {
    SFX_incidental(SND_SAMPLE_EXPLOSION);
    Physics_queue_explosion(p, PAL3);
}

BossHead *BossHead_init(Board *b, fix16 x, fix16 y) {
    BossHead *bh = (BossHead *)Hittable_init(sizeof(BossHead), b, x, y);

    Hittable *h = (Hittable *)bh;
    h->team = TEAM_ENEMY;
    h->hp = 128;
    h->weight = 20;
    h->explosion_priority = 60;

    Physics *p = (Physics *)bh;
    p->spr_def = &SPR_BOSS_HEAD;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_del_callback(p, _BossHead_del);
    Physics_add_update_callback(p, _BossHead_update);
    Physics_add_sprite(p);

    return bh;
}
