#include "bh.h"

Bullet *BULLETS_ALL[NUM_TEAMS][BULLET_MAX_PER_TEAM];

void Bullet_all_init(void) {
    for (u8 i = 0; i < NUM_TEAMS; ++i) {
        for (u8 j = 0; j < BULLET_MAX_PER_TEAM; ++j) {
            BULLETS_ALL[i][j] = NULL;
        }
    }
}

void _Bullet_del(Physics *p) {
    Bullet *b = (Bullet *)p;
    BULLETS_ALL[b->team][b->bullet_id] = NULL;
}

Bullet *Bullet_init(Board *board, fix16 x, fix16 y, fix16 dx, fix16 dy, Team team) {
    for (u8 id = 0; id < BULLET_MAX_PER_TEAM; ++id) {
        if (!BULLETS_ALL[team][id]) {
            Physics *p = Physics_init(sizeof(Bullet), board, x, y);
            Bullet *b = (Bullet *)p;
            b->team = team;
            b->bullet_id = id;
            Physics_add_del_callback(p, _Bullet_del);
            p->spr_def = team == TEAM_PLAYER ? &SPR_BULLET_ALLY : &SPR_BULLET_ENEMY;
            p->pal = PAL3;
            p->ttl = BULLET_TTL;
            p->x = x;
            p->y = y;
            p->dx = dx;
            p->dy = dy;
            p->spr_offset_x = -4;
            p->spr_offset_y = -4;
            BULLETS_ALL[team][id] = b;
            Physics_add_sprite(p);
            return b;
        }
    }
    return NULL;
}

void Bullet_del(Bullet *b) {
    Physics_del((Physics *)b);
}

void Bullet_hit_effect(Bullet *b, Hittable *hit) {
    if (hit->is_block) return;
    Physics *p = (Physics *)b;
    if (hit->team == TEAM_PLAYER) {
        SFX_incidental(SND_SAMPLE_HIT_PC);
    } else if (hit->team == TEAM_ENEMY) {
        SFX_incidental(SND_SAMPLE_HIT_DRONE);
    }
    if (Physics_queue_full()) return;
    PhysicsQueueRequest *r = st_calloc(1, sizeof(PhysicsQueueRequest));
    r->board = p->board;
    r->spr_def = b->team == TEAM_PLAYER ? &SPR_ALLY_HIT : &SPR_ENEMY_HIT;
    r->x = p->x;
    r->y = p->y;
    r->pal = PAL3;
    r->ttl = 30;
    r->spr_offset_x = -4;
    r->spr_offset_y = -4;
    if (!Physics_queue_add(r)) free(r); 
}
