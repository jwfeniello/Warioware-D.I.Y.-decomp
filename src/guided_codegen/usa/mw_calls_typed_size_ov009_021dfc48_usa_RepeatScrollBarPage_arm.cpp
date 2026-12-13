/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatScrollBarPage ov009_021dfc48_usa_RepeatScrollBarPage
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
void PlaySoundEffect(unsigned char *, int);
extern unsigned char gTouchInput[];
unsigned short *GetTouchPosition(unsigned char *);
}

/* Step of the held scroll bar track (BOARD_HANDLER_PAGE_REPEAT): every
 * BOARD_SCROLL_FRAMES frames pages the list again towards the touch, as
 * PageScrollBarAtTouch does. */
extern "C" void RepeatScrollBarPage(MessageBoard *board) {
  if (--board->repeatTimer >= 0)
    return;
  int touchY = GetTouchPosition(gTouchInput)[1];
  short top = board->scrollBar[BOARD_BAR_THUMB_TOP].y;
  short bottom = board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y;
  if (touchY < top) {
    board->scrollTarget -= BOARD_PAGE_PIXELS;
    board->scrollFrom = board->scrollY;
    if (board->scrollTarget < 0)
      board->scrollTarget = 0;
    else
      PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
    board->scrollFrames = BOARD_SCROLL_FRAMES;
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  } else if (touchY > bottom) {
    board->scrollTarget += BOARD_PAGE_PIXELS;
    board->scrollFrom = board->scrollY;
    int end = (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT;
    if (board->scrollTarget > end)
      board->scrollTarget = end;
    else
      PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
    board->scrollFrames = BOARD_SCROLL_FRAMES;
    PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  }
  board->repeatTimer = BOARD_SCROLL_FRAMES;
}
