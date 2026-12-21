#include "wwdiy/message_board.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, int);
void StopSoundEffect(void *, int);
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
    StopSoundEffect(board->base.sounds[0], BOARD_SOUND_STOP_DROP);
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_DROP);
}
