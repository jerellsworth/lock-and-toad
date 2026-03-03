#include "bh.h"

Player *PLAYER_ALL[PLAYER_MAX_PLAYERS];

void Player_all_init(void) {
    for (u16 i = 0; i < PLAYER_MAX_PLAYERS; ++i) {
        PLAYER_ALL[i] = NULL;
    }
}

void Player_all_update(void) {
    for (u16 i = 0; i < PLAYER_MAX_PLAYERS; ++i) {
        Player *p = PLAYER_ALL[i];
        if (!p) continue;
        Player_update(p);
    }
}

void Player_all_del(void) {
    for (u16 i = 0; i < PLAYER_MAX_PLAYERS; ++i) {
        Player *p = PLAYER_ALL[i];
        if (!p) continue;
        Player_del(p);
    }
}

Player *Player_init(u8 joy, u8 ai) {
    u16 id = 0;
    for (; id < PLAYER_MAX_PLAYERS; ++id) {
        if (!PLAYER_ALL[id]) {
            Player *p = st_calloc(1, sizeof(Player));
            p->joy = joy;
            p->ai = ai;
            p->player_id = id;
            p->pause_cooldown = 30;
            PLAYER_ALL[id] = p;
            return p;
        }
    }
    return NULL;
}

void Player_del(Player *p) {
    PLAYER_ALL[p->player_id] = NULL;
    free(p);
}

void _Player_pause(Player *p) {
    u8 code_buttons_entered = 0;
    SFX_incidental(SND_SAMPLE_PAUSE);
    const SpriteDefinition *spr_def = &SPR_PAUSE;
    if (ROUND_CURRENT && (ROUND_CURRENT->type == ROUND_TYPE_BONUS)) {
        spr_def = &SPR_PAUSE_SKIP;
    }
    Sprite *spr = SPR_addSpriteSafe(
        spr_def,
        80 ,
        92,
        TILE_ATTR(PAL3, FALSE, FALSE, FALSE)
    );
    SPR_setDepth(spr, (-0x8000));
    SPR_update();
    for (u16 i = 0; i < 30; ++i) {
        SYS_doVBlankProcess();
    }
    while (TRUE) {
        u16 joy = JOY_readJoypad(JOY_ALL);
        if (joy & BUTTON_START) {
            SFX_incidental(SND_SAMPLE_UNPAUSE);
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
                    PLAYER_CHAR_INVINCIBILITY = !PLAYER_CHAR_INVINCIBILITY;
                } else if (joy & BUTTON_C) {
                    p->dbg_emergency_win_button = TRUE;
                    PlayerChar_del(p->pc);
                    SPR_releaseSprite(spr);
                    return;
                }
                break;
        }

        if (joy & BUTTON_A) {
            PlayerChar_del(p->pc);
            break;
        } 
        SYS_doVBlankProcess();
    }
    SPR_releaseSprite(spr);
}

void Player_update(Player *p) {
    u16 joy = JOY_readJoypad(p->joy);
    if (p->pause_cooldown > 0) --p->pause_cooldown;
    if ((joy & BUTTON_START) && p->pause_cooldown == 0) {
        _Player_pause(p);
        p->pause_cooldown = 30;
    }
    if (!p->pc) return;
    fix16 dx = 0;
    fix16 dy = 0;
    bool strafing = joy & (BUTTON_A | BUTTON_MODE);
    if (joy & BUTTON_B) {
        if (PlayerChar_shoot(p->pc)) return;
    }
    if (joy & BUTTON_C) {
        if (PlayerChar_kick(p->pc)) return;
    }
    if (strafing && (!p->pc->strafing)) {
        PlayerChar_align_to_grid(p->pc);
    }
    p->pc->strafing = strafing;
    if (joy & BUTTON_UP) {
        dy = -PLAYER_CHAR_SPEED;
    } else if (joy & BUTTON_DOWN) {
        dy = PLAYER_CHAR_SPEED;
    }
    if (joy & BUTTON_LEFT) {
        dx = -PLAYER_CHAR_SPEED;
    } else if (joy & BUTTON_RIGHT) {
        dx = PLAYER_CHAR_SPEED;
    }
    Critter_walk((Critter *)(p->pc), dx, dy, strafing, FALSE);
}

void Player_set_pc(Player *p, PlayerChar *pc) {
    if (!(p && pc)) return;
    p->pc = pc;
    pc->player = p;
}
