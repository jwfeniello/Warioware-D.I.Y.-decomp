/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PageScrollBarAtTouch ov009_021dfaf4_usa_PageScrollBarAtTouch
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
extern SceneCallback gBoardHandlers[];
void PlaySoundEffect(unsigned char *, int);
extern unsigned char gTouchInput[];
unsigned short *GetTouchPosition(unsigned char *);
}

/* The scroll bar track is touched (BOARD_HANDLER_PAGE): sets the track's
 * release callbacks (ClearSceneCallbackSlots) and its repeat step
 * (RepeatScrollBarPage), then scrolls the list a page (seven rows) up when
 * the touch is above the thumb, or down when it is below, at most to the
 * top or the end. The scroll sound plays when the target was not clamped,
 * and once more in any case. */
extern "C" void PageScrollBarAtTouch(MessageBoard *board, MenuSprite *track) {
  int touchY = GetTouchPosition(gTouchInput)[1];
  short top = board->scrollBar[BOARD_BAR_THUMB_TOP].y;
  short bottom = board->scrollBar[BOARD_BAR_THUMB_BOTTOM].y;
  SceneCallback release, callback7C, repeat;
  release = gBoardHandlers[BOARD_HANDLER_PAGE_STOP + 1];
  release.adjust -= SCENE_CALLBACK_ADJUST;
  track->release = release;
  callback7C = gBoardHandlers[BOARD_HANDLER_PAGE_STOP];
  callback7C.adjust -= SCENE_CALLBACK_ADJUST;
  track->leave = callback7C;
  repeat = gBoardHandlers[BOARD_HANDLER_PAGE_REPEAT];
  repeat.adjust -= SCENE_CALLBACK_ADJUST;
  track->step = repeat;
  if (touchY < top) {
    board->scrollTarget -= BOARD_PAGE_PIXELS;
    board->scrollFrom = board->scrollY;
    if (board->scrollTarget < 0)
      board->scrollTarget = 0;
    else
      PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
    board->scrollFrames = BOARD_SCROLL_FRAMES;
  } else if (touchY > bottom) {
    board->scrollTarget += BOARD_PAGE_PIXELS;
    board->scrollFrom = board->scrollY;
    int end = (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT;
    if (board->scrollTarget > end)
      board->scrollTarget = end;
    else
      PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
    board->scrollFrames = BOARD_SCROLL_FRAMES;
  }
  board->repeatTimer = BOARD_SCROLL_FRAMES;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
}
