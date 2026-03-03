#ifndef ROUND_H
#define ROUND_H

#include "bh.h"

#define ROUND_N_LEVELS 32

extern Round *ROUND_CURRENT;

enum RoundType_e {
    ROUND_TYPE_NORMAL,
    ROUND_TYPE_BONUS,
    ROUND_TYPE_BOSS
};

struct Round_s {
    u8 round_no;
    const u8 *layout;
    u32 layout_len;
    bool won;
    RoundType type;
};

Round *Round_init(u8 round_no);
void Round_del(Round *r);
void Round_run(Round *r, u16 deaths);
void Round_print_score(void);

#endif
