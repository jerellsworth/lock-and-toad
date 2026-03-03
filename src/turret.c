#include "bh.h"

void _Turret_fire(Turret *t) {
    Physics *p = (Physics *)t;
    fix16 cos_theta = cosFix16(t->theta);
    fix16 sin_theta = sinFix16(t->theta);
    fix16 x = p->x + fix16Mul(cos_theta, FIX16(8));
    fix16 y = p->y + fix16Mul(sin_theta, FIX16(8));
    fix16 dx = fix16Mul(cos_theta, TURRET_BULLET_SPEED);
    fix16 dy = fix16Mul(sin_theta, TURRET_BULLET_SPEED);
    SFX_incidental(SND_SAMPLE_FWUMP);
    Bullet_init(p->board, x, y, dx, dy, ((Hittable *)t)->team);
}

void _Turret_set_anim(Turret *t) {
    Physics *p = (Physics *)t;
    bool vflip = FALSE;;
    u8 anim;
    switch (t->theta) {
        case 256:
            anim = 8;
            vflip = TRUE;
            break;
        case 288:
            anim = 7;
            vflip = TRUE;
            break;
        case 320:
            anim = 6;
            vflip = TRUE;
            break;
        case 352:
            anim = 5;
            vflip = TRUE;
            break;
        case 384:
            anim = 4;
            vflip = TRUE;
            break;
        case 416:
            anim = 3;
            vflip = TRUE;
            break;
        case 448:
            anim = 2;
            vflip = TRUE;
            break;
        case 480:
            anim = 1;
            vflip = TRUE;
            break;
        case 512:
            anim = 0;
            break;
        case 544:
            anim = 1;
            break;
        case 576:
            anim = 2;
            break;
        case 608:
            anim = 3;
            break;
        case 640:
            anim = 4;
            break;
        case 672:
            anim = 5;
            break;
        case 704:
            anim = 6;
            break;
        case 736:
            anim = 7;
            break;
        case 768:
            anim = 8;
            break;
        default:
            
            char buf[41];
            sprintf(buf, "%d", t->theta);
            VDP_drawText(buf, 0, 0);
            while (TRUE) {
                SYS_doVBlankProcess();
            }

            anim = 0;
            break;
    }
    SPR_setAnim(p->spr, anim);
    SPR_setVFlip(p->spr, vflip);
}

bool _Turret_update(Physics *p) {
    Turret *t = (Turret *)p;
    switch(t->state) {
        case TURRET_STATE_IDLE:
            --t->frames_til_decision;
            if (t->frames_til_decision == 0) {
                t->state = TURRET_STATE_FIRING;
                t->theta = 512;
                t->dir = 32; 
                t->frames_til_decision = TURRET_FRAMES_TIL_ROTATE;
                t->laps = 0;
            }
            break;
        case TURRET_STATE_FIRING:
            --t->frames_til_decision;
            if (t->frames_til_decision == (TURRET_FRAMES_TIL_ROTATE >> 1)) {
                _Turret_fire(t);
            }
            if (t->frames_til_decision == 0) {
                if (t->theta == 512) {
                    ++t->laps;
                    if (t->laps >= 3) {
                        t->state = TURRET_STATE_IDLE;
                        t->frames_til_decision = TURRET_FRAMES_IDLE;
                        break;
                    }
                }
                t->theta += t->dir;
                if (t->theta >= 768) {
                    t->theta = 768;
                    t->dir = -32;
                } else if (t->theta <= 256) {
                    t->theta = 256;
                    t->dir = 32;
                }
                _Turret_set_anim(t);
                t->frames_til_decision = TURRET_FRAMES_TIL_ROTATE;
            }
            break;
    }
    return FALSE;
}

void _Turret_del(Physics *p) {
    SFX_incidental(SND_SAMPLE_EXPLOSION);
    Physics_queue_explosion(p, PAL3);
    if (p->board->turrets > 0) --p->board->turrets;
    Turret *t = (Turret *)p;
    p->board->blocks[t->board_row][t->board_col] = NULL;
}

Turret *Turret_init(Board *b, fix16 x, fix16 y) {
    Turret *t = (Turret *)Hittable_init(sizeof(Turret), b, x, y);
    t->theta = 512;
    t->dir = 32; 
    t->frames_til_decision = 1 + random_with_max(TURRET_FRAMES_IDLE);
    t->state = TURRET_STATE_IDLE;
    t->board_col = fix16ToRoundedInt(x) >> 4;
    t->board_row = fix16ToRoundedInt(y) >> 4;

    Hittable *h = (Hittable *)t;
    h->team = TEAM_ENEMY;
    h->hp = 12;
    h->weight = 20;
    h->explosion_priority = 50;
    h->fixed = TRUE;
    b->blocks[t->board_row][t->board_col] = h;

    Physics *p = (Physics *)t;
    p->spr_def = &SPR_TURRET;
    p->pal = PAL2;
    p->spr_offset_x = -8;
    p->spr_offset_y = -8;
    p->width = FIX16(16);
    p->height = FIX16(16);
    Physics_add_del_callback(p, _Turret_del);
    Physics_add_update_callback(p, _Turret_update);
    Physics_add_sprite(p);
    _Turret_set_anim(t);

    ++b->turrets;
    return t;
}
