/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginScrollBarDrag ov009_021dfd90_usa_BeginScrollBarDrag
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "wwdiy/message_board.h"
extern "C" {
extern SceneCallback gBoardHandlers[];
void PlaySoundEffect(unsigned char *, int);
extern unsigned char gTouchInput[];
unsigned short *GetTouchPosition(unsigned char *);
void SetEntryAnimation(MenuSprite *, int, int);
}

/* The scroll bar thumb is touched (BOARD_HANDLER_DRAG_THUMB): sets the
 * thumb's release callback (SelectEntryAndPlaySound) and its drag step
 * (UpdateScrollBarDrag), shows animation 1 (held) on the thumb pieces and
 * both ends, keeps the touch and the thumb's position, and starts the grab
 * and drag sounds. */
extern "C" void BeginScrollBarDrag(MessageBoard *board, MenuSprite *thumb) {
  SceneCallback release, drag;
  release = gBoardHandlers[BOARD_HANDLER_DROP];
  release.adjust -= SCENE_CALLBACK_ADJUST;
  thumb->release = release;
  drag = gBoardHandlers[BOARD_HANDLER_DRAG];
  drag.adjust -= SCENE_CALLBACK_ADJUST;
  thumb->step = drag;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SCROLL);
  for (int piece = BOARD_BAR_THUMB; piece <= BOARD_BAR_THUMB_BOTTOM; piece++)
    SetEntryAnimation(&board->scrollBar[piece], 0, 1);
  board->dragStartX = GetTouchPosition(gTouchInput)[0];
  board->dragStartY = GetTouchPosition(gTouchInput)[1];
  board->dragStartThumbY = board->scrollBar[BOARD_BAR_THUMB].y;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_GRAB);
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_DRAG);
  board->dragResting = 0;
}
