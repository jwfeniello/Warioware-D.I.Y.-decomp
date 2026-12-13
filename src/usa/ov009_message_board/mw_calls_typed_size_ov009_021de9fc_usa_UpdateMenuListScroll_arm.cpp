/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMessageBoard ov009_021de9fc_usa_UpdateMenuListScroll
#define StartInterpolationReversed target_0200c558
#define RunMessageBoardSequence target_021e02ec
#define PositionMenuScrollBar target_021e01c4
#define RefreshThreadRows target_021e0bc0
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
int StartInterpolationReversed(int, int, int, int, int);
void RunMessageBoardSequence(MessageBoard *), PositionMenuScrollBar(MessageBoard *),
    RefreshThreadRows(MessageBoard *);
}
/* The scene's control (base.control); its virtual slot 3 updates it with
 * the frame time. */
struct MenuView {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void update(int);
};

/* The board's per-frame update (Thunk_UpdateMenuListScroll): moves the
 * list scroll one frame towards scrollTarget, and once the start screen is
 * gone (step BOARD_STEP_IDLE or later) scrolls the thread window (sub BG0
 * and detailList), the row backgrounds (main BG1), the rows and the
 * cursor; then runs the step sequence, places the scroll bar, refreshes
 * the rows and updates the scene's control with the frame time. */
extern "C" void UpdateMessageBoard(MessageBoard *board) {
  if (board->scrollFrames) {
    --board->scrollFrames;
    board->scrollY =
        StartInterpolationReversed(BOARD_SCROLL_FRAMES - board->scrollFrames, 0, BOARD_SCROLL_FRAMES,
                        board->scrollFrom, board->scrollTarget);
  }
  if (board->sequence.step >= BOARD_STEP_IDLE) {
    gScreens[SCREEN_SUB].bgScroll[0][1] = -board->detailY;
    board->detailList.y = board->detailY;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = board->scrollY % BOARD_BG_REPEAT_PIXELS;
    board->rowList.y = (-board->scrollY) % BOARD_ROW_GROUP_PIXELS;
    board->cursorList.y = -board->scrollY;
  }
  RunMessageBoardSequence(board);
  PositionMenuScrollBar(board);
  RefreshThreadRows(board);
  /* The frame time from the virtual base (vtable[-3] holds its offset). */
  int offset = (*(int **)board)[-3];
  ((MenuView *)&board->base.control)->update(*(int *)((unsigned char *)board + offset + BOARD_VIRTUAL_BASE_TIME));
}
