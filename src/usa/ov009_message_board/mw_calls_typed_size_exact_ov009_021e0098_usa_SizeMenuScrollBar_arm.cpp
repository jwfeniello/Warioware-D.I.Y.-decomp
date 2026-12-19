/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeMenuScrollBar ov009_021e0098_usa_SizeMenuScrollBar
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" void SetControlVisibility(void *, int);

/* Sizes the scroll bar thumb for the number of threads (called by the
 * setup): with fewer than eight threads the bar is hidden. Otherwise the
 * thumb is 7 / threadCount of BOARD_THUMB_SPAN pixels plus 16, made of
 * 16-pixel pieces from BOARD_THUMB_TOP (the last one shorter); the unused
 * pieces get the y of the last one, its ends sit 8 pixels outside it, and
 * thumbTravel is what is left down to BOARD_THUMB_TRAVEL_END. The second
 * loop reads and writes the sprites one index lower than the first, as
 * the retail code does; PositionBoardScrollBar sets them again from thumbY
 * every frame. */
extern "C" void SizeMenuScrollBar(MessageBoard *board) {
  if (board->threadCount < BOARD_PAGE_ROWS + 1) {
    SetControlVisibility(&board->scrollBarList, 0);
    return;
  }
  int left = ((BOARD_PAGE_ROWS * 4096 / board->threadCount) * BOARD_THUMB_SPAN) / 4096 + BOARD_THUMB_PIECE_HEIGHT;
  int count = left / BOARD_THUMB_PIECE_HEIGHT;
  count++;
  for (int i = 0; i < count; i++) {
    if (left >= BOARD_THUMB_PIECE_HEIGHT) {
      board->scrollBar[BOARD_BAR_THUMB + i].y = board->thumbY[i] =
          BOARD_THUMB_TOP + i * BOARD_THUMB_PIECE_HEIGHT;
    } else {
      board->scrollBar[BOARD_BAR_THUMB + i].y = board->thumbY[i] =
          BOARD_THUMB_TOP + (i - 1) * BOARD_THUMB_PIECE_HEIGHT + left;
    }
    left -= BOARD_THUMB_PIECE_HEIGHT;
  }
  for (int i = count; i < BOARD_THUMB_PIECES; i++) {
    int y = board->scrollBar[count].y;
    board->thumbY[i] = y;
    board->scrollBar[i].y = y;
  }
  board->scrollBar[BOARD_BAR_THUMB_TOP].y = board->thumbY[0] - 8;
  board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y = board->thumbY[BOARD_THUMB_PIECES - 1] + 8;
  board->thumbTravel = BOARD_THUMB_TRAVEL_END - board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y;
}
