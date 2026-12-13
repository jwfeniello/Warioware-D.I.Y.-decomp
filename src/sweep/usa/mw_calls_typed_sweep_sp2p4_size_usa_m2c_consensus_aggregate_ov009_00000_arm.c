/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndScrollBarDrag ov009_021dff60_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "wwdiy/message_board.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, int);
void PlaySoundEffectAlt(void *, int);
void SetEntryAnimation(void *, int, int);

/* The scroll bar thumb is let go (BOARD_HANDLER_DROP, the release callback
 * BeginScrollBarDrag stores): clears the thumb's release and step
 * callbacks, shows animation 0 on the thumb pieces and both ends, stops the
 * drag sound and plays the drop sound. */
void EndScrollBarDrag(MessageBoard *board, MenuSprite *thumb) {
    int piece;

    piece = BOARD_BAR_THUMB;
    thumb->release = gNoCallback;
    thumb->step = gNoCallback;
    do {
        SetEntryAnimation(&board->scrollBar[piece], 0, 0);
        piece += 1;
    } while (piece <= BOARD_BAR_THUMB_BOTTOM);
    PlaySoundEffectAlt(board->base.sounds[0], BOARD_SOUND_STOP_DROP);
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_DROP);
}
