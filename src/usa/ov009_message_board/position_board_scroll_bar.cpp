#include "wwdiy/message_board.h"
extern "C" void SetControlVisibility(MenuSprite *, int);

/* Every frame: draws the scroll bar's thumb from seven pieces and two end
 * pieces, hiding pieces that fall on the same place, and moves them down by
 * the part of the list scrolled so far. */
extern "C" void PositionBoardScrollBar(MessageBoard *board) {
  for (int i = 0; i < BOARD_THUMB_PIECES; i++) {
    board->scrollBar[BOARD_BAR_THUMB + i].y = board->thumbY[i];
    if (i > 0 && board->thumbY[i] == board->thumbY[i - 1])
      SetControlVisibility(&board->scrollBar[BOARD_BAR_THUMB + i], 0);
  }
  board->scrollBar[BOARD_BAR_THUMB_TOP].y = board->thumbY[0] - 8;
  board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y = board->thumbY[BOARD_THUMB_PIECES - 1] + 8;
  int scrolled = (board->scrollY << 12) / ((board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT);
  short travel = scrolled * board->thumbTravel / 4096;
  if (travel < 0)
    travel = 0;
  for (int i = 0; i < BOARD_THUMB_PIECES; i++)
    board->scrollBar[BOARD_BAR_THUMB + i].y += travel;
  board->scrollBar[BOARD_BAR_THUMB_TOP].y += travel;
  board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y += travel;
}
