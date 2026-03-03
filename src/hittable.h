#ifndef HITTABLE_H
#define HITTABLE_H

#include "bh.h"

#define HITTABLE_KICK_VELOCITY FIX16(1.72)
#define HITTABLE_PUSH_VELOCITY FIX16(0.70)
#define HITTABLE_KICK_DRAG FIX16(0.025)
#define HITTABLE_MAX_OBJECTS 30

extern Hittable *HITTABLE_ALL[];

struct Hittable_s {
    Physics p;
    u16 hittable_id;
    u16 hp;
    Team team;
    OnHit on_hit;
    OnCollide on_collide;
    HittableCallback on_move;
    HittableCallback on_stop;
    HittableCallback on_stop_slide;
    u8 frames_pushed;
    Hittable *colliding_with;
    bool is_block;
    bool is_player_char;
    bool fixed;
    bool aligned;
    u8 weight;
    u8 explosion_priority;
    bool kicked;
    Direction kicked_dir;
    Hittable *_next;
};

void Hittable_all_init(void);

Hittable *Hittable_init(u16 size, Board *board, fix16 x, fix16 y);
void Hittable_del(Hittable *h);
bool Hittable_get_hit(Hittable *h, Bullet *other, bool *deleted);
void Hittable_get_kicked(Hittable *h, Direction d, fix16 velocity);
Hittable *Hittable_get_at(fix16 x, fix16 y);
void Hittable_align_to_grid(Hittable *h);

#endif
