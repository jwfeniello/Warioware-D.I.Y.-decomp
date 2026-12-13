/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollBarDrag ov009_021dfe80_usa_UpdateScrollBarDrag
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
void PlaySoundEffect(unsigned char *, int);
extern unsigned char gTouchInput[];
unsigned short *GetTouchPosition(unsigned char *);
void PlaySoundEffectAlt(unsigned char *, int);
}

/* Step of the held scroll bar thumb (BOARD_HANDLER_DRAG): follows the
 * touch with the thumb's top, within its travel, and sets the list scroll
 * at once to the same fraction of the list (20.12 fixed point);
 * PositionMenuScrollBar then places the thumb from the scroll. The drag sound stops
 * while the scroll position stays the same and starts again when it
 * changes. */
extern "C" void UpdateScrollBarDrag(MessageBoard *board) {
  int touchY = GetTouchPosition(gTouchInput)[1];
  int y = board->dragStartThumbY + (touchY - board->dragStartY);
  int top = board->thumbY[0];
  int bottom = top + board->thumbTravel;
  if (y < top)
    y = top;
  if (y > bottom)
    y = bottom;
  int last = board->scrollTarget;
  int fraction = (y - top) * 4096 / board->thumbTravel;
  int scroll = fraction * ((board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT) / 4096;
  board->scrollY = scroll;
  board->scrollTarget = scroll;
  if (!board->dragResting) {
    if (last == board->scrollTarget) {
      PlaySoundEffectAlt(board->base.sounds[0], BOARD_SOUND_STOP_REST);
      board->dragResting = 1;
    }
  } else if (last != board->scrollTarget) {
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_DRAG);
    board->dragResting = 0;
  }
}
