#include "wwdiy/message_board.h"
extern "C" {
extern SceneCallback gBoardHandlers[];
void PlaySoundEffect(unsigned char *, int);
void ShowButtonStateAndPlaySound(MessageBoard *, MenuSprite *, int, int, int);
}

/* The up arrow is touched (BOARD_HANDLER_UP): presses the button, sets its
 * release callbacks and the repeat step (ScrollListPageBackward) and
 * scrolls the list one row up, at most to the top. The scroll sound is
 * played twice, as in the retail code. */
extern "C" void ScrollMenuListUp(MessageBoard *board, MenuSprite *arrow) {
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  ShowButtonStateAndPlaySound(board, arrow, 0, 1, 0);
  SceneCallback release, callback7C, repeat;
  release = gBoardHandlers[BOARD_HANDLER_UP_RELEASE + 1];
  release.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->release = release;
  callback7C = gBoardHandlers[BOARD_HANDLER_UP_RELEASE];
  callback7C.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->leave = callback7C;
  repeat = gBoardHandlers[BOARD_HANDLER_UP_REPEAT];
  repeat.adjust -= SCENE_CALLBACK_ADJUST;
  arrow->step = repeat;
  board->scrollTarget -= BOARD_ROW_HEIGHT;
  board->scrollFrom = board->scrollY;
  if (board->scrollTarget < 0)
    board->scrollTarget = 0;
  board->scrollFrames = BOARD_SCROLL_FRAMES;
  board->repeatTimer = BOARD_SCROLL_FRAMES;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
}
