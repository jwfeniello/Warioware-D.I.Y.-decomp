#include "wwdiy/message_board.h"
#include "wwdiy/decls/main_system.h"


/* Step of the held down arrow (BOARD_HANDLER_DOWN_REPEAT): every
 * BOARD_SCROLL_FRAMES frames scrolls the list one row further down, at
 * most to its end, with the scroll sound when it moved. */
void RepeatScrollDown(MessageBoard *board) {
    int previous;
    int end;

    if (--board->repeatTimer >= 0) {
        return;
    }
    previous = board->scrollTarget;
    board->scrollTarget = previous + BOARD_ROW_HEIGHT;
    board->scrollFrom = board->scrollY;
    end = (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT;
    if (board->scrollTarget > end) {
        board->scrollTarget = end;
    }
    board->scrollFrames = BOARD_SCROLL_FRAMES;
    board->repeatTimer = BOARD_SCROLL_FRAMES;
    if (previous == board->scrollTarget) {
        return;
    }
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
}
