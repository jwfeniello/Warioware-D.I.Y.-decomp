/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollMenuListDown ov009_021df93c_usa_ScrollMenuListDown
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
extern SceneCallback gBoardHandlers[];
void PlaySoundEffect(unsigned char *, int);
void ShowButtonStateAndPlaySound(MessageBoard *, MenuSprite *, int, int, int);
}

/* The down arrow is touched (BOARD_HANDLER_DOWN): presses the button, sets
 * its release callbacks and the repeat step (ScrollListDownStep) and
 * scrolls the list one row down, at most to its end. The scroll sound is
 * played twice, as in the retail code. */
extern "C" void ScrollMenuListDown(MessageBoard *board, MenuSprite *arrow) {
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  ShowButtonStateAndPlaySound(board, arrow, 0, 1, 0);
  SceneCallback release, callback7C, repeat;
  release = gBoardHandlers[BOARD_HANDLER_DOWN_RELEASE + 1];
  release.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->release = release;
  callback7C = gBoardHandlers[BOARD_HANDLER_DOWN_RELEASE];
  callback7C.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->leave = callback7C;
  repeat = gBoardHandlers[BOARD_HANDLER_DOWN_REPEAT];
  repeat.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->step = repeat;
  board->scrollTarget += BOARD_ROW_HEIGHT;
  board->scrollFrom = board->scrollY;
  int end = (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT;
  if (board->scrollTarget > end)
    board->scrollTarget = end;
  board->scrollFrames = BOARD_SCROLL_FRAMES;
  board->repeatTimer = BOARD_SCROLL_FRAMES;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
}
