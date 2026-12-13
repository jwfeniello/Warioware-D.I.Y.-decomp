/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseScrollUpArrow ov009_021df8e0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseScrollDownArrow ov009_021dfa98_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/message_board.h"

extern SceneCallback gNoCallback;
void ActivateButtonAndPlaySound(void *, void *, unsigned char, int, int);

/* The up arrow is let go (BOARD_HANDLER_UP_RELEASE): releases the button
 * and clears the callbacks ScrollMenuListUp set, which stops the repeat. */
void ReleaseScrollUpArrow(MessageBoard *board, MenuSprite *arrow) {
    ActivateButtonAndPlaySound(board, arrow, 0U, 0, 0);
    arrow->release = gNoCallback;
    arrow->leave = gNoCallback;
    arrow->step = gNoCallback;
}

/* The same for the down arrow (BOARD_HANDLER_DOWN_RELEASE, set by
 * ScrollMenuListDown). */
void ReleaseScrollDownArrow(MessageBoard *board, MenuSprite *arrow) {
    ActivateButtonAndPlaySound(board, arrow, 0U, 0, 0);
    arrow->release = gNoCallback;
    arrow->leave = gNoCallback;
    arrow->step = gNoCallback;
}
