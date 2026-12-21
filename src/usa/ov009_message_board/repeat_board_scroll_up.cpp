#include "wwdiy/message_board.h"

extern "C" void PlaySoundEffect(void *, int);

/* While the scroll bar's up arrow is held: once the repeat timer runs out,
 * scrolls the thread list up one row and starts the timer again. */
extern "C" void RepeatBoardScrollUp(MessageBoard *board) {
  if (--board->repeatTimer < 0) {
    int oldTarget = board->scrollTarget;
    board->scrollTarget = oldTarget - BOARD_ROW_HEIGHT;
    board->scrollFrom = board->scrollY;
    if (board->scrollTarget < 0)
      board->scrollTarget = 0;
    board->scrollFrames = BOARD_SCROLL_FRAMES;
    board->repeatTimer = BOARD_SCROLL_FRAMES;
    if (oldTarget != board->scrollTarget)
      PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  }
}
