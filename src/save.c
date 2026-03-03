#include "bh.h"

void Save_make_save(u8 current_level, u16 deaths, u32 ticks_elapsed) {
    SRAM_enable();
    SRAM_writeLong(0, 0xD066);
    SRAM_writeByte(4, current_level);
    SRAM_writeWord(5, deaths);
    SRAM_writeLong(7, ticks_elapsed);
    SRAM_disable();
}

bool Save_load_save(u8 *current_level, u16 *deaths, u32 *ticks_elapsed) {
    SRAM_enableRO();
    if (SRAM_readLong(0) != 0xD066) return FALSE;
    *current_level = SRAM_readByte(4);
    *deaths = SRAM_readWord(5);
    *ticks_elapsed = SRAM_readLong(7);
    SRAM_disable();
    return TRUE;
}
