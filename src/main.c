#include "bh.h"

bool _title(void) {
    // TRUE iff we're going to level select menu
    VDP_drawImageEx(
        BG_B,
        &IMG_TITLE,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );
    char buf[41];
    sprintf(buf, "%d.%d.%d", VER_MAJ, VER_MIN, VER_MICRO);
    VDP_drawTextBG(BG_B, buf, 40 - strlen(buf), 27);
    u8 code_buttons_entered = 0;
    bool lvl_select = FALSE;
    agg_and_fade_to_all(
        PAL_TITLE.data, 
        PAL_BLOCK.data,
        PAL_FROG.data,
        PAL_BULLET.data,
        30
    );
    while (TRUE) {
        SYS_doVBlankProcess();
        random();
        u16 joy = JOY_readJoypad(JOY_ALL);
        if (joy & BUTTON_START) {
            break;
        }
        switch (code_buttons_entered) {
            case 0:
                if (joy & BUTTON_UP) {
                    ++code_buttons_entered;
                }
                break;
            case 1:
                if (joy & BUTTON_DOWN) {
                    ++code_buttons_entered;
                }
                break;
            case 2:
                if (joy & BUTTON_LEFT) {
                    ++code_buttons_entered;
                }
                break;
            case 3:
                if (joy & BUTTON_RIGHT) {
                    ++code_buttons_entered;
                }
                break;
            case 4:
                if (joy & BUTTON_B) {
                    code_buttons_entered = 0;
                    SFX_incidental(SND_SAMPLE_HIT_PC);
                    lvl_select = TRUE;
                }
                break;
        }

    }
    SFX_incidental(SND_SAMPLE_HIT_PC);
    PAL_fadeOut(
        0,
        63,
        5,
        FALSE
    );
    return lvl_select;
}

void _print_start_level(u8 round) {
    char buf[41];
    sprintf(buf, "START LEVEL: %02d", round);
    VDP_drawText(buf, 12, 10);
}

void _menu_lvl_select(u8 *current_level, u16 *deaths, u32 *ticks_elapsed) {
    s16 round = 1;
    VDP_drawImageEx(
        BG_B,
        &IMG_TITLE_NO_TEXT,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );
    agg_and_fade_to_all(
        PAL_TITLE_NO_TEXT.data, 
        PAL_BLOCK.data,
        PAL_FROG.data,
        PAL_BULLET.data,
        5     
    );
    _print_start_level(round);
    for (u16 i = 0; i < 30; ++i) {
        SYS_doVBlankProcess();
    }
    u8 cooldown = 0;
    while (TRUE) {
        if (cooldown == 0) {
            u16 joy = JOY_readJoypad(JOY_ALL);
            if (joy & BUTTON_LEFT) {
                if (round > 1) {
                    --round;
                    cooldown = 5;
                    _print_start_level(round);
                }
            } else if (joy & BUTTON_RIGHT) {
                if (round < ROUND_N_LEVELS) {
                    ++round;
                    cooldown = 5;
                    _print_start_level(round);
                }
            } else if (joy & BUTTON_UP) {
                if (round > 1) {
                    round = max(round - 10, 1);
                    cooldown = 5;
                    _print_start_level(round);
                }
            } else if (joy & BUTTON_DOWN) {
                if (round < ROUND_N_LEVELS) {
                    round = min(round + 10, ROUND_N_LEVELS);
                    cooldown = 5;
                    _print_start_level(round);
                }
            } else if (joy & BUTTON_GO) {
                break;
            }
        } else {
            --cooldown;
        }
        SYS_doVBlankProcess();
    }
    SFX_incidental(SND_SAMPLE_HIT_PC);
    *current_level = round;
    *deaths = 0;
    *ticks_elapsed = 0;
}

bool _MENU_LOAD;

int _menu_cb_load(Menu_Item *mi) {
    _MENU_LOAD = TRUE;
    mi->parent->completed = TRUE;
    return 0;
}

int _menu_cb_new(Menu_Item *mi) {
    _MENU_LOAD = FALSE;
    mi->parent->completed = TRUE;
    return 0;
}

void _menu_save_load(u8 *current_level, u16 *deaths, u32 *ticks_elapsed) {
    VDP_drawImageEx(
        BG_B,
        &IMG_TITLE_NO_TEXT,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );
    agg_and_fade_to_all(
        PAL_TITLE_NO_TEXT.data, 
        PAL_BLOCK.data,
        PAL_FROG.data,
        PAL_BULLET.data,
        5     
    );
    Menu *m = Menu_new(13, 13);
    u8 load_current_level;
    u16 load_deaths;
    u32 load_ticks_elapsed;
    Menu_Item *mi;
    if (Save_load_save(&load_current_level, &load_deaths, &load_ticks_elapsed)) {
        char buf[41];
        sprintf(buf, "LOAD (round: %d)", load_current_level);
        mi = Menu_add_item(m, buf);
        mi->select_cb = _menu_cb_load;
    }
    mi = Menu_add_item(m, "NEW GAME");
    mi->select_cb = _menu_cb_new;
    Menu_run(m);
    if (_MENU_LOAD) {
        *current_level = load_current_level;
        *deaths = load_deaths;
        *ticks_elapsed = load_ticks_elapsed;
    } else {
        *current_level = 1;
        *deaths = 0;
        *ticks_elapsed = 0;
    }
    Menu_del(m);
    SPR_update();
    SFX_incidental(SND_SAMPLE_HIT_PC);
}

void _win(u8 start_round, u32 start_time, u16 deaths) {
    XGM_startPlay(XGM_WIN);
    VDP_drawImage(BG_B, &IMG_WIN, 0, 0);
    VDP_drawImageEx(
        BG_B,
        &IMG_WIN,
        TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX),
        0,
        0,
        FALSE,
        TRUE
    );

    u32 total_seconds_elapsed = (getTime(TRUE) - start_time) >> 8;
    u16 seconds = total_seconds_elapsed % 60;
    u16 minutes = (total_seconds_elapsed / 60) % 60;
    u16 hours = total_seconds_elapsed / 3600;
    char buf[41];
    sprintf(buf, "ELAPSED: %02d:%02d:%02d", hours, minutes, seconds);
    VDP_drawText(buf, 12, 22);
    if (deaths == 0) {
        VDP_drawText("NO MISS!", 16, 24);
    } else {
        sprintf(buf, "TIMES CROAKED: %d", deaths);
        VDP_drawText(buf, 12, 24);
    }

    agg_and_fade_to_all(
        PAL_BG_WIN.data,
        PAL_BLOCK.data,
        PAL_FROG.data,
        PAL_BULLET.data,
        60
    );
    
    while (!(JOY_readJoypad(JOY_ALL) & BUTTON_START)) {
        SYS_doVBlankProcess();
    }
    XGM_stopPlay();
    PAL_fadeOut(
        0,
        63,
        30,
        FALSE
    );
}

int main(bool hard_reset) {
    if (!hard_reset) SYS_hardReset();

    SFX_init();

    while (TRUE) {
        VDP_init();
        SPR_init();
        VDP_loadFont(&TLS_FONT, DMA);
        PAL_setPalette(PAL0, palette_black, DMA);
        PAL_setPalette(PAL1, palette_black, DMA);
        PAL_setPalette(PAL2, palette_black, DMA);
        PAL_setPalette(PAL3, palette_black, DMA);

        VDP_setTextPriority(FALSE);
        VDP_setTextPalette(PAL2);

        bool lvl_select = _title(); 
        u8 round_no;
        u16 deaths;
        u32 ticks_elapsed;
        if (lvl_select) {
            _menu_lvl_select(&round_no, &deaths, &ticks_elapsed);
        } else {
            _menu_save_load(&round_no, &deaths, &ticks_elapsed);
        }
        PAL_fadeOut(
            0,
            63,
            30,
            FALSE
        );

        u8 start_round = round_no;

        u16 tile_idx = TILE_USER_INDEX;
        BG_init(&tile_idx);
        Tiles_init(tile_idx);
        Player_all_init();

        Player_init(JOY_1, 0);
        Jukebox_init();

        VDP_clearPlane(BG_A, TRUE);
        VDP_setTextPalette(PAL3);
        agg_and_fade_to_all(
            PAL_BG_RESET.data, 
            PAL_BLOCK.data,
            PAL_FROG.data,
            PAL_BULLET.data,
            30
        );

        u32 start_time = getTime(TRUE) - ticks_elapsed;
        while (TRUE) {
            Round *r = Round_init(round_no);
            Round_run(r, deaths);
            if (r->won) {
                if (round_no >= ROUND_N_LEVELS) {
                    break;
                }
                ++round_no;
                Save_make_save(
                    round_no,
                    deaths,
                    getTime(TRUE) - start_time
                );
            } else {
                ++deaths;
            }
            Round_del(r);
        }
        
        SPR_update();
        VDP_clearPlane(BG_A, TRUE);
        XGM_stopPlay();
        _win(start_round, start_time, deaths);

        Player_all_del();
        BG_del();
    }
    SFX_cleanup();
}
