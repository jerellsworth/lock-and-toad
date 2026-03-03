#include "bh.h"

Round *ROUND_CURRENT = NULL;;

const u16 _PAL_WHITE[64] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

void _Round_set_layout(Round *r) {
    r->type = ROUND_TYPE_NORMAL;
    switch(r->round_no) {
        case 1:
            r->layout = BOARD_01;
            r->layout_len = sizeof(BOARD_01);
            break;
        case 2:
            r->layout = BOARD_02;
            r->layout_len = sizeof(BOARD_02);
            break;
        case 3:
            r->layout = BOARD_03;
            r->layout_len = sizeof(BOARD_03);
            break;
        case 4:
            r->layout = BOARD_04;
            r->layout_len = sizeof(BOARD_04);
            break;
        case 5:
            r->layout = BOARD_05;
            r->layout_len = sizeof(BOARD_05);
            break;
        case 6:
            r->layout = BOARD_06;
            r->layout_len = sizeof(BOARD_06);
            break;
        case 7:
            r->layout = BOARD_07;
            r->layout_len = sizeof(BOARD_07);
            break;
        case 8:
            r->layout = BOARD_08;
            r->layout_len = sizeof(BOARD_08);
            break;
        case 9:
            r->layout = BOARD_09;
            r->layout_len = sizeof(BOARD_09);
            break;
        case 10:
            r->layout = BOARD_10;
            r->layout_len = sizeof(BOARD_10);
            break;
        case 11:
            r->layout = BOARD_11;
            r->layout_len = sizeof(BOARD_11);
            break;
        case 12:
            r->layout = BOARD_12;
            r->layout_len = sizeof(BOARD_12);
            break;
        case 13:
            r->layout = BOARD_13;
            r->layout_len = sizeof(BOARD_13);
            break;
        case 14:
            r->layout = BOARD_14;
            r->layout_len = sizeof(BOARD_14);
            break;
        case 15:
            r->layout = BOARD_15;
            r->layout_len = sizeof(BOARD_15);
            break;
        case 16:
            r->layout = BOARD_16;
            r->layout_len = sizeof(BOARD_16);
            break;
        case 17:
            r->layout = BOARD_17;
            r->layout_len = sizeof(BOARD_17);
            break;
        case 18:
            r->layout = BOARD_18;
            r->layout_len = sizeof(BOARD_18);
            break;
        case 19:
            r->layout = BOARD_BONUS;
            r->layout_len = sizeof(BOARD_BONUS);
            r->type = ROUND_TYPE_BONUS;
            break;
        case 20:
            r->layout = BOARD_19;
            r->layout_len = sizeof(BOARD_19);
            break;
        case 21:
            r->layout = BOARD_20;
            r->layout_len = sizeof(BOARD_20);
            break;
        case 22:
            r->layout = BOARD_21;
            r->layout_len = sizeof(BOARD_21);
            break;
        case 23:
            r->layout = BOARD_22;
            r->layout_len = sizeof(BOARD_22);
            break;
        case 24:
            r->layout = BOARD_23;
            r->layout_len = sizeof(BOARD_23);
            break;
        case 25:
            r->layout = BOARD_24;
            r->layout_len = sizeof(BOARD_24);
            break;
        case 26:
            r->layout = BOARD_25;
            r->layout_len = sizeof(BOARD_25);
            break;
        case 27:
            r->layout = BOARD_26;
            r->layout_len = sizeof(BOARD_26);
            break;
        case 28:
            r->layout = BOARD_27;
            r->layout_len = sizeof(BOARD_27);
            break;
        case 29:
            r->layout = BOARD_28;
            r->layout_len = sizeof(BOARD_28);
            break;
        case 30:
            r->layout = BOARD_29;
            r->layout_len = sizeof(BOARD_29);
            break;
        case 31:
            r->layout = BOARD_30;
            r->layout_len = sizeof(BOARD_30);
            break;
        case 32:
            r->layout = BOARD_BOSS;
            r->layout_len = sizeof(BOARD_BOSS);
            r->type = ROUND_TYPE_BOSS;
            break;
        default:
            r->layout = BOARD_01;
            r->layout_len = sizeof(BOARD_01);
            break;
    }
}

Round *Round_init(u8 round_no) {
    Round *r = st_calloc(1, sizeof(Round));
    r->round_no = round_no;
    _Round_set_layout(r);
    return r;
}

void Round_del(Round *r) {
    free(r);
}

void _Round_print_seconds(u8 seconds) {
    char buf[7];
    sprintf(buf, "S: %3d", seconds);
    VDP_drawText(buf, 16, 12);
}

void Round_print_score(void) {
    char buf[7];
    sprintf(buf, "   %3d", PLAYER_ALL[0]->score);
    VDP_drawText(buf, 16, 13);
}

void Round_run(Round *r, u16 deaths) {
    ROUND_CURRENT = r;
    Physics_all_init();
    Hittable_all_init();
    Bullet_all_init();
    Spawner_all_init();
    Physics_queue_init();

    VDP_clearPlane(BG_A, TRUE);
    Board *board = Board_init(r->layout, r->layout_len, r->type == ROUND_TYPE_BONUS);
    Board_draw(board);
    VDP_clearTileMapRect(BG_B, 0, 27, 24, 1);
    char buf[41];
    sprintf(buf, "ROUND: %02d - CROAKED: %03d", r->round_no, deaths);
    VDP_drawText(buf, 0, 27);

    u16 frames = 0;
    switch (r->type) {
        case ROUND_TYPE_BONUS:
            PAL_setPalette(PAL2, PAL_DRONE_BONUS.data, DMA);
            XGM_startPlay(XGM_BONUS);
            Sprite *spr_bonus_round = SPR_addSpriteSafe(
                &SPR_BONUS_ROUND,
                80,
                100,
                TILE_ATTR(PAL3, FALSE, FALSE, FALSE)
            );
            for (u8 i = 0; i < 120; ++i) {
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            SPR_releaseSprite(spr_bonus_round);
            for (u8 i = 0; i < 30; ++i) {
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            u8 seconds_remaining = 59;
            u8 frames_remaining = 60;
            _Round_print_seconds(seconds_remaining);
            Round_print_score();
            while (TRUE) {
                --frames_remaining;
                if (frames_remaining == 0) {
                    if (seconds_remaining == 0) {
                        _Round_print_seconds(seconds_remaining);
                        break;
                    }
                    --seconds_remaining;
                    frames_remaining = 60;
                    _Round_print_seconds(seconds_remaining);
                }
                if (!(PLAYER_ALL[0]->pc)) break;
                Physics_queue_process();
                Player_all_update();
                Physics_all_update();
                Spawner_all_update();
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            r->won = TRUE;
            char buf[12];
            sprintf(buf, "SCORE: %3d!", PLAYER_ALL[0]->score);
            for (u8 row = 0; row < 28; ++row) {
                u8 col = 0;
                while (col < 40) {
                    Physics_queue_process();
                    Physics_all_update();
                    SPR_update();
                    SYS_doVBlankProcess();
                    VDP_drawTextBG(BG_A, buf, col, row);
                    col += 12;
                }
            }
            for (u16 i = 0; i < 300; ++i) {
                Physics_queue_process();
                Physics_all_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            XGM_stopPlay();
            Jukebox_init();
            PAL_setPalette(PAL2, PAL_FROG.data, DMA);
            break;
        case ROUND_TYPE_BOSS:
            XGM_setLoopNumber(-1);
            XGM_startPlay(XGM_BOSS);
            Sprite *spr_label = SPR_addSpriteSafe(
                &SPR_RIBBIT_FROM_THE_GIBBET,
                84,
                88,
                TILE_ATTR(PAL3, FALSE, FALSE, FALSE)
            );
            for (u8 i = 0; i < 120; ++i) {
                if (!(i & 15)) {
                    SPR_setPosition(
                        spr_label,
                        80 + random_with_max(8),
                        84 + random_with_max(8) 
                    );
                }
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            SPR_releaseSprite(spr_label);
            while (TRUE) {
                ++frames;
                if (!(frames & 63)) {
                    if (Board_check_win(board)) {
                        r->won = TRUE;
                        break;
                    }
                }
                if (!(PLAYER_ALL[0]->pc)) break;
                Physics_queue_process();
                Player_all_update();
                Physics_all_update();
                Spawner_all_update();
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
            }
            if (PLAYER_ALL[0]->dbg_emergency_win_button) {
                PLAYER_ALL[0]->dbg_emergency_win_button = FALSE;
                r->won = TRUE;
            }
            if (r->won) {
                XGM_stopPlay();
                for (u16 i = 0; i < 300; ++i) {
                    if (i == 240) {
                         PAL_fadeTo(0, 63, _PAL_WHITE, 60, TRUE);
                    }
                    if (!(i & 7)) {
                        PhysicsQueueRequest *r = st_calloc(1, sizeof(PhysicsQueueRequest));
                        r->spr_def = &SPR_EXPLOSION;
                        r->pal = PAL3;
                        r->ttl = 8 * 7;
                        r->spr_offset_x = -8;
                        r->spr_offset_y = -8;
                        r->x = FIX16(8 + random_with_max(320 - 16));
                        r->y = FIX16(8 + random_with_max(224 - 16));
                        if (!Physics_queue_add(r)) free(r);
                        SFX_incidental(SND_SAMPLE_EXPLOSION);
                    }
                    Physics_queue_process();
                    Physics_all_update();
                    SPR_update();
                    SYS_doVBlankProcess();
                }
                PAL_interruptFade();
                Jukebox_init();
            } else {
                for (u8 i = 0; i < 60; ++i) {
                    Physics_queue_process();
                    Physics_all_update();
                    SPR_update();
                    SYS_doVBlankProcess();
                }
            }
            break;
        case ROUND_TYPE_NORMAL:
            while (TRUE) {
                ++frames;
                if (!(frames & 63)) {
                    if (Board_check_win(board)) {
                        r->won = TRUE;
                        break;
                    }
                }
                if (!(PLAYER_ALL[0]->pc)) break;
                Physics_queue_process();
                Player_all_update();
                Physics_all_update();
                Spawner_all_update();
                BG_update();
                SPR_update();
                SYS_doVBlankProcess();
                Jukebox_update();
            }

            if (PLAYER_ALL[0]->dbg_emergency_win_button) {
                PLAYER_ALL[0]->dbg_emergency_win_button = FALSE;
                r->won = TRUE;
            }

            if (r->won) {
                SFX_incidental(SND_SAMPLE_GOOD_JOB);
                for (u8 row = 0; row < 28; ++row) {
                    u8 col = 0;
                    while (col < 40) {
                        Physics_queue_process();
                        Physics_all_update();
                        SPR_update();
                        SYS_doVBlankProcess();
                        VDP_drawTextBG(BG_A, "GOOD JOB! ", col, row);
                        col += sizeof("GOOD JOB! ") - 1;
                    }
                }
            } else {
                for (u8 i = 0; i < 60; ++i) {
                    Physics_queue_process();
                    Physics_all_update();
                    SPR_update();
                    SYS_doVBlankProcess();
                }
            }
            break;
    }

    Physics_queue_del();
    Board_undraw(board);
    Board_del(board);
    Physics_all_del();
    /* We run Physics_all_del twice since sometimes deleting a physics creates
     * a new physics
     */
    Spawner_all_del();
    ROUND_CURRENT = NULL;
}
