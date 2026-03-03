#include "bh.h"

bool _Chaingun_player_in_site(Chaingun *cg) {
    Physics *pcg = (Physics *)cg;
    PlayerChar *tgt = PLAYER_ALL[0]->pc;
    if (!tgt) return FALSE;
    Physics *ptgt = (Physics *)tgt;
    if (ptgt->x >= pcg->x) return FALSE;
    if (abs(ptgt->y - pcg->y) > FIX16(32)) return FALSE;
    return TRUE;
}

void _Chaingun_fire(Chaingun *cg) {
    Physics *p = (Physics *)cg;
    u16 theta = 512;
    fix16 x = p->x - FIX16(8);
    fix16 y = p->y;
    theta = theta_add(
        theta,
        -CHAINGUN_FIRE_VARIATION + random_with_max(CHAINGUN_FIRE_VARIATION << 1)
    );
    fix16 dx = fix16Mul(cosFix16(theta), CHAINGUN_BULLET_SPEED);
    fix16 dy = fix16Mul(sinFix16(theta), CHAINGUN_BULLET_SPEED);
    SFX_incidental(SND_SAMPLE_CHAINGUN);
    Bullet_init(p->board, x, y, dx, dy, ((Hittable *)cg)->team);
}

bool _Chaingun_update(Physics *p) {
    Chaingun *cg = (Chaingun *)p;
    switch(cg->state) {
        case CHAINGUN_STATE_IDLE:
            --cg->frames_til_decision;
            if (cg->frames_til_decision == 0) {
                if (_Chaingun_player_in_site(cg)) {
                    cg->state = CHAINGUN_STATE_SPINUP;
                    SPR_setAnim(p->spr, 1);
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_WARMUP;
                    SFX_incidental(SND_SAMPLE_CHAINGUN_SPINUP);
                } else {
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_DECISION;
                }
            }
            break;
        case CHAINGUN_STATE_SPINUP:
            --cg->frames_til_decision;
            if (cg->frames_til_decision == 0) {
                if (_Chaingun_player_in_site(cg)) {
                    cg->state = CHAINGUN_STATE_SHOOT;
                    SPR_setAnim(p->spr, 0);
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_STOP_FIRING;
                    cg->frames_til_fire = CHAINGUN_FRAMES_TIL_FIRE;
                    SFX_incidental(SND_SAMPLE_CHAINGUN_SPINNING);
                } else {
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_COOLDOWN;
                    cg->state = CHAINGUN_STATE_SPINDOWN;
                    SPR_setAnim(p->spr, 1);
                    SFX_incidental(SND_SAMPLE_CHAINGUN_SPINDOWN);
                }
            }
            break;
        case CHAINGUN_STATE_SHOOT:
            --cg->frames_til_fire;
            if (cg->frames_til_fire == 0) {
                _Chaingun_fire(cg);
                cg->frames_til_fire = CHAINGUN_FRAMES_TIL_FIRE;
            }
            --cg->frames_til_decision;
            if (cg->frames_til_decision == 0) {
                if (_Chaingun_player_in_site(cg)) {
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_STOP_FIRING;
                    SFX_incidental(SND_SAMPLE_CHAINGUN_SPINNING);
                } else {
                    cg->frames_til_decision = CHAINGUN_FRAMES_TIL_COOLDOWN;
                    cg->state = CHAINGUN_STATE_SPINDOWN;
                    SPR_setAnim(p->spr, 1);
                    SFX_incidental(SND_SAMPLE_CHAINGUN_SPINDOWN);
                }
            }
            break;
        case CHAINGUN_STATE_SPINDOWN:
            --cg->frames_til_decision;
            if (cg->frames_til_decision == 0) {
                cg->state = CHAINGUN_STATE_IDLE;
                SPR_setAnim(p->spr, 2);
                cg->frames_til_decision = CHAINGUN_FRAMES_TIL_DECISION;
            }
            break;
    }
    return FALSE;
}

void _Chaingun_del(Physics *p) {
    SFX_incidental(SND_SAMPLE_EXPLOSION);
    Physics_queue_explosion(p, PAL3);
    if (p->board->turrets > 0) --p->board->turrets;
    Chaingun *cg = (Chaingun *)p;
    p->board->blocks[cg->board_row][cg->board_col] = NULL;
}

Chaingun *Chaingun_init(Board *board, fix16 x, fix16 y) {
    Chaingun *cg = (Chaingun *)Hittable_init(sizeof(Chaingun), board, x, y);
    cg->state = CHAINGUN_STATE_IDLE;
    cg->frames_til_decision = 1 + random_with_max(CHAINGUN_FRAMES_TIL_DECISION);
    cg->frames_til_fire = CHAINGUN_FRAMES_TIL_FIRE;
    cg->board_col = fix16ToRoundedInt(x) >> 4;
    cg->board_row = fix16ToRoundedInt(y) >> 4;

    Hittable *h = (Hittable *)cg;
    h->team = TEAM_ENEMY;
    h->hp = 12;
    h->weight = 20;
    h->explosion_priority = 50;
    h->fixed = TRUE;
    board->blocks[cg->board_row][cg->board_col] = h;

    Physics *p = (Physics *)cg;
    p->spr_def = &SPR_CHAINGUN;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_del_callback(p, _Chaingun_del);
    Physics_add_update_callback(p, _Chaingun_update);
    Physics_add_sprite(p);
    SPR_setAnim(p->spr, 2);

    ++board->turrets;
    return cg;
}
