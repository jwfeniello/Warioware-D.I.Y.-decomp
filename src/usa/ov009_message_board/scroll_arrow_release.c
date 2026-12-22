#include "wwdiy/message_board.h"
#include "wwdiy/decls/main_game_systems.h"

extern SceneCallback gNoCallback;

/* The up arrow is let go (BOARD_HANDLER_UP_RELEASE): releases the button
 * and clears the callbacks ScrollMenuListUp set, which stops the repeat. */
void ReleaseScrollUpArrow(MessageBoard *board, MenuSprite *arrow) {
    ShowButtonStateAndPlaySound(board, arrow, 0U, 0, 0);
    arrow->release = gNoCallback;
    arrow->leave = gNoCallback;
    arrow->step = gNoCallback;
}

/* The same for the down arrow (BOARD_HANDLER_DOWN_RELEASE, set by
 * ScrollMenuListDown). */
void ReleaseScrollDownArrow(MessageBoard *board, MenuSprite *arrow) {
    ShowButtonStateAndPlaySound(board, arrow, 0U, 0, 0);
    arrow->release = gNoCallback;
    arrow->leave = gNoCallback;
    arrow->step = gNoCallback;
}
