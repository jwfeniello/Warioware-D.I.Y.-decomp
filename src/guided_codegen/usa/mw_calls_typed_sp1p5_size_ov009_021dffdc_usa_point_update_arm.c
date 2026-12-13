/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMessageBoardBack ov009_021dffdc_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/message_board.h"

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern int gBoardHandlers[];
extern int ShowControlWithParams();
extern int ActivateButtonAndPlaySound();

/* The back button (BOARD_HANDLER_BACK): presses it, fades the screen out
 * and then leaves the board (BOARD_HANDLER_LEAVE,
 * ExitSceneAndCommitSave_021e0044). */
void PressMessageBoardBack(MessageBoard *board, void *button) {
    int outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((int) board, button, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((int) &board->fade, SCENE_FADE_OUT, 0x10, 1, (signed char) outgoing_0);
    {
        struct Point { int x, y; } point;
        point.x = VOLATILE(gBoardHandlers[BOARD_HANDLER_LEAVE * 2]);
        point.y = VOLATILE(gBoardHandlers[BOARD_HANDLER_LEAVE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(board->fade.done) = point;
    }
}
