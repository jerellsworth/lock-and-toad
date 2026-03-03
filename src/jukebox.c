#include "bh.h"

Jukebox _JUKEBOX;

void Jukebox_init(void) {
    _JUKEBOX.song_idx = random_with_max(JUKEBOX_N_SONGS - 1);
    _JUKEBOX.gap_frames_remaining = 1;
    XGM_setLoopNumber(0);
}

void Jukebox_update(void) {
    if (XGM_isPlaying()) return;
    --_JUKEBOX.gap_frames_remaining;
    if (_JUKEBOX.gap_frames_remaining == 0) {
        if (_JUKEBOX.song_idx >= JUKEBOX_N_SONGS - 1) {
            _JUKEBOX.song_idx = 0;
        } else {
            ++_JUKEBOX.song_idx;
        }
        _JUKEBOX.gap_frames_remaining = JUKEBOX_GAP_FRAMES;
        const u8 *song;
        switch (_JUKEBOX.song_idx) {
            case 1:
                song = XGM_FIGHTING_2;
                break;
            case 2:
                song = XGM_FIGHTING_4;
                break;
            default:
                song = XGM_FIGHTING_1;
                break;
        }
        XGM_startPlay(song);
    }
}
