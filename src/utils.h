#ifndef UTILS_H
#define UTILS_H

#include "bh.h"

#define LN2 FIX16(0.69)
#define DELTA FIX16(0.015625)
#define BUTTON_GO (BUTTON_START | BUTTON_A | BUTTON_B | BUTTON_C)

enum Direction_e {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3
};

void *st_calloc(u16 nitems, u16 size);
u16 random_with_max(u16 max);
u16 theta_add(s16 theta, s16 dtheta);
char *heap_str(char *str);
void agg_and_fade_to_all(
    const u16 *pal_0_data,
    const u16 *pal_1_data,
    const u16 *pal_2_data,
    const u16 *pal_3_data,
    u16 numFrame
);
void normalize(fix16 x, fix16 y, fix16 v, fix16 *norm_x, fix16 *norm_y);
s16 st_atan(fix16 y, fix16 x);
fix32 fix16MulTo32(fix16 val1, fix16 val2);
fix16 st_dist(s16 dx, s16 dy);
u16 num_set_bits(u16 x);
s8 sgn(s16 x);

#endif
