#ifndef SAVE_H
#define SAVE_H

#include "bh.h"

void Save_make_save(u8 current_level, u16 deaths, u32 ticks_elapsed);
bool Save_load_save(u8 *current_level, u16 *deaths, u32 *ticks_elapsed);

#endif
