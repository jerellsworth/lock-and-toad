#include "bh.h"

Spawner *_ALL_SPAWNER[SPAWNER_MAX_SPAWNERS];

void _Spawner_del(Spawner *s) {
    if (s->drone) {
        s->drone->spawner = NULL;
    }
    _ALL_SPAWNER[s->spawner_id] = NULL;
    free(s);
}

void _Spawner_update(Spawner *s) {
    if (s->drone) return;

    if (s->wait_frames > 0) {
        --s->wait_frames;
        return;
    }

    if (s->board->blocks[s->row][s->col]) return;

    for (u16 i = 0; i < HITTABLE_MAX_OBJECTS; ++i) {
        // don't spawn if there's something on top of me
        Physics *p = (Physics *)HITTABLE_ALL[i];
        if (!(s->collision_maxx <= p->collision_minx
              || p->collision_maxx <= s->collision_minx
              || s->collision_maxy <= p->collision_miny
              || p->collision_maxy <= s->collision_miny
            )) {
            s->wait_frames = 60;
            return;
        }
    }
     
    Drone *d = Drone_init(s->board, FIX16((s->col << 4) + 8), FIX16((s->row << 4) + 8), s->bonus_round);
    d->spawner = s;
    s->drone = d;
    s->wait_frames = s->bonus_round ? 1 : SPAWNER_WAIT_FRAMES;
}

Spawner *Spawner_init(Board *b, u8 col, u8 row, bool bonus_round) {
    for (u8 i = 0; i < SPAWNER_MAX_SPAWNERS; ++i) {
        if (!(_ALL_SPAWNER[i])) {
            Spawner *s = st_calloc(1, sizeof(Spawner));
            s->spawner_id = i;
            s->row = row;
            s->col = col;
            s->board = b;
            s->collision_minx = FIX16(col << 4);
            s->collision_maxx = s->collision_minx + FIX16(16);
            s->collision_miny = FIX16(row << 4);
            s->collision_maxy = s->collision_miny + FIX16(16);
            s->bonus_round = bonus_round;
            _ALL_SPAWNER[i] = s;
            return s;
        }
    }
    return NULL;
}

void Spawner_all_init(void) {
    for (u8 i = 0; i < SPAWNER_MAX_SPAWNERS; ++i) {
        _ALL_SPAWNER[i] = NULL;
    }
}

void Spawner_all_update(void) {
    for (u8 i = 0; i < SPAWNER_MAX_SPAWNERS; ++i) {
        Spawner *s = _ALL_SPAWNER[i];
        if (!s) continue;
        _Spawner_update(s);
    }
}

void Spawner_all_del(void) {
    for (u8 i = 0; i < SPAWNER_MAX_SPAWNERS; ++i) {
        Spawner *s = _ALL_SPAWNER[i];
        if (!s) continue;
        _Spawner_del(s);
    }
}
