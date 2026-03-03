#include "bh.h"

PhysicsQueueRequest *_PHYSICS_QUEUE[PHYSICS_QUEUE_MAX_LEN];
u16 _PHYSICS_QUEUE_LEN;
u16 _N_PARTICLES;

void Physics_queue_init(void) {
    _PHYSICS_QUEUE_LEN = 0;
}

void _Particle_del(Physics *p) {
    if (_N_PARTICLES > 0) {
        --_N_PARTICLES;
    }
}

void Physics_queue_process(void) {
    while (_PHYSICS_QUEUE_LEN > 0) {
        PhysicsQueueRequest *r = _PHYSICS_QUEUE[_PHYSICS_QUEUE_LEN - 1];
        if (_N_PARTICLES <= MAX_PARTICLES) {
            Physics *p = Physics_init(0, r->board, r->x, r->y);
            if (p) {
                p->spr_def = r->spr_def;
                p->pal = r->pal;
                p->ttl = r->ttl;
                p->dx = r->dx;
                p->dy = r->dy;
                p->spr_offset_x = r->spr_offset_x;
                p->spr_offset_y = r->spr_offset_y;
                Physics_add_del_callback(p, _Particle_del);
                Physics_add_sprite(p);
                if (r->anim > 0) {
                    SPR_setAnim(p->spr, r->anim);
                }
                SPR_setDepth(p->spr, (-0x8000));
                ++_N_PARTICLES;
            }
        }
        free(r);
        --_PHYSICS_QUEUE_LEN;
    }
}

void Physics_queue_del(void) {
    for (u8 i = 0; i < _PHYSICS_QUEUE_LEN; ++i) free(_PHYSICS_QUEUE[i]);
    _PHYSICS_QUEUE_LEN = 0;
}

bool Physics_queue_full(void) {
    return _PHYSICS_QUEUE_LEN >= PHYSICS_QUEUE_MAX_LEN;
}

bool Physics_queue_add(PhysicsQueueRequest *r) {
    if (_PHYSICS_QUEUE_LEN >= PHYSICS_QUEUE_MAX_LEN) return FALSE;
    _PHYSICS_QUEUE[_PHYSICS_QUEUE_LEN] = r;
    ++_PHYSICS_QUEUE_LEN;
    return TRUE;
}

void Physics_queue_explosion(Physics *parent, u8 pal) {
    PhysicsQueueRequest *r = st_calloc(1, sizeof(PhysicsQueueRequest));
    r->spr_def = &SPR_EXPLOSION;
    r->pal = pal;
    r->ttl = 8 * 7;
    r->spr_offset_x = -8;
    r->spr_offset_y = -8;
    r->x = parent->x;
    r->y = parent->y;
    if (!Physics_queue_add(r)) free(r);
}
