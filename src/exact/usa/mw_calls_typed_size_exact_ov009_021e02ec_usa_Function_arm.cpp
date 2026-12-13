/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunMessageBoardSequence ov009_021e02ec_usa_Function
#define DrawThreadTitle target_021e0dcc
#define SetControlVisibility target_0200ea20
#define DrawThreadPosts target_021e06fc
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define AdvanceSequenceCounter target_02001c50
#define SetWidgetSpritePriority target_0200a90c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define InterpolateQuadratic target_0200c4e8
#define StartInterpolationReversed target_0200c558
#define gScreens target_020c94f4
/* NAMES END */
typedef short s16;
typedef int s32;
#include "wwdiy/message_board.h"
#include "wwdiy/save.h"

extern "C" {
extern SaveManager gSaveManager;
extern u8 gBoardThreadOrder[];
extern u8 gBoardThreadStates[];
extern SaveManagerHigh gSaveManagerHigh;
void AdvanceSequenceCounter(void *, int);
void DrawThreadTitle(MessageBoard *, int);
void SetControlVisibility(void *, int);
void SetWidgetSpritePriority(void *);
void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
int InterpolateQuadratic(int, int, int, int, int);
int StartInterpolationReversed(int, int, int, int, int);
void DrawThreadPosts(MessageBoard *, int);
}

/* Runs the board's step sequence (enum BoardStep), called every frame by
 * UpdateMenuListScroll: the start screen while the thread titles are drawn,
 * the scroll to the first thread with a new mark, then the sliding of the
 * thread window. */
extern "C" void RunMessageBoardSequence(MessageBoard *board) {
  int thread;
  int target;
  int arrived;
  /* The frame time from the virtual base (vtable[-3] holds its offset). */
  int virtualBase = *(s32 *)(*(u8 **)board - 0xc);
  AdvanceSequenceCounter(&board->sequence, *(s32 *)((u8 *)board + virtualBase + BOARD_VIRTUAL_BASE_TIME));
  switch (board->sequence.step) {
  case BOARD_STEP_START:
    for (thread = 0; thread < BOARD_THREADS; thread++) {
      if (board->titleDrawn[thread] == 0) {
        DrawThreadTitle(board, thread);
        break;
      }
    }
    if (board->sequence.time > BOARD_START_TIME)
      board->sequence.next = BOARD_STEP_CLOSE_START;
    break;
  case BOARD_STEP_CLOSE_START: {
    for (thread = 0; thread < BOARD_THREADS; thread++) {
      if (board->titleDrawn[thread] == 0)
        DrawThreadTitle(board, thread);
    }
    int scale = (12 - board->sequence.time / 4096) * BOARD_START_SCALE_STEP;
    if (scale < 1) {
      SetControlVisibility(&board->startSprites[1], 0);
      scale = 1;
    }
    *(s32 *)(board->startSprites[1].image + BOARD_START_SPRITE_SCALE) = scale;
    SetWidgetSpritePriority(board->startSprites[1].image);
    if (board->sequence.time > BOARD_CLOSE_START_TIME) {
      SetControlVisibility(&board->startList, 0);
      gScreens[SCREEN_MAIN].layers = BOARD_LAYERS_LIST;
      board->sequence.next = BOARD_STEP_SCROLL_TO_NEW;
      board->selectedRow = 0;
      for (thread = 0; thread < BOARD_THREADS; thread++) {
        if (board->threadNew[gSaveManager.record.threadOrder[thread]] != 0) {
          board->selectedRow = thread;
          break;
        }
      }
      MoveWidgetToAbsolutePositionAlt(&board->cursor, 120,
                                      (s16)(board->selectedRow * BOARD_ROW_HEIGHT + 24), 0, 4);
    }
    break;
  }
  case BOARD_STEP_SCROLL_TO_NEW: {
    int end;
    target = board->selectedRow * BOARD_ROW_HEIGHT;
    end = (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT;
    if (target > end)
      target = end;
    if (target < 0)
      target = 0;
    board->scrollY += BOARD_SELECT_SCROLL_SPEED;
    arrived = 0;
    if (board->scrollY >= target) {
      board->scrollY = target;
      arrived = 1;
    }
    gScreens[SCREEN_MAIN].bgScroll[1][1] = board->scrollY % BOARD_BG_REPEAT_PIXELS;
    board->rowList.y = (-board->scrollY) % BOARD_ROW_GROUP_PIXELS;
    board->cursorList.y = -board->scrollY;
    if (board->sequence.time > BOARD_OPEN_TIME && arrived != 0) {
      board->scrollY = target;
      board->scrollTarget = target;
      board->detailFrames = BOARD_DETAIL_FRAMES;
      board->detailFrom = board->detailY;
      board->detailTo = 0;
      thread = gBoardThreadOrder[board->selectedRow];
      board->selectedThread = thread;
      if (gBoardThreadStates[thread] == BOARD_THREAD_UNREAD) {
        gBoardThreadStates[thread] = BOARD_THREAD_READ;
        gSaveManagerHigh.dirty = 1;
      }
      DrawThreadPosts(board, board->selectedThread);
      board->backList.flags &= ~SCENE_CONTROL_LOCKED;
      board->rowList.flags &= ~SCENE_CONTROL_LOCKED;
      board->scrollBarList.flags &= ~SCENE_CONTROL_LOCKED;
      board->sequence.next = BOARD_STEP_IDLE;
    }
    break;
  }
  case BOARD_STEP_IDLE:
    if (board->threadCount != 0 && board->sequence.time > BOARD_SLIDE_TIME && board->detailFrames != 0) {
      board->detailFrames--;
      board->detailY =
          InterpolateQuadratic(BOARD_DETAIL_FRAMES - board->detailFrames, 0, BOARD_DETAIL_FRAMES,
                               board->detailFrom, board->detailTo);
    }
    break;
  case BOARD_STEP_CHANGE_THREAD:
    if (board->detailFrames != 0) {
      board->detailFrames--;
      board->detailY =
          StartInterpolationReversed(BOARD_DETAIL_FRAMES - board->detailFrames, 0, BOARD_DETAIL_FRAMES,
                                     board->detailFrom, board->detailTo);
      if (board->detailFrames == 0 && board->detailY != 0) {
        board->detailFrames = BOARD_DETAIL_FRAMES;
        board->detailFrom = board->detailY;
        board->detailTo = 0;
        DrawThreadPosts(board, board->selectedThread);
        board->sequence.next = BOARD_STEP_IDLE;
      }
    }
    break;
  }
}
