/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTouchedThread ov009_021df65c_usa_SelectTouchedListEntry_v0
#define gSaveManager target_021a2d24
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/message_board.h"
#include "wwdiy/save.h"
extern "C" {
void PlaySoundEffect(u8 *, int);
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(u8 *);
void MoveWidgetToAbsolutePositionAlt(MenuSprite *, short, short, int, unsigned char);
extern u8 gBoardThreadStates[];
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
}

/* The touch area of the rows, in screen y. */
#define BOARD_ROWS_TOP 14
#define BOARD_ROWS_BOTTOM 146

/* A thread row is touched (BOARD_HANDLER_ROW, the press handler of the
 * row buttons): when the touch is inside the list and the row holds a
 * thread other than the selected one, the selected thread loses its "new"
 * mark and the touched row becomes the selection; the cursor moves to it,
 * an unread thread becomes read (the save is marked dirty), and step
 * BOARD_STEP_CHANGE_THREAD slides the thread window out to show the new
 * thread. The states are read through a volatile pointer: a plain read
 * compiles differently. */
extern "C" void SelectTouchedThread(MessageBoard *board, MenuSprite *button) {
  int y = GetTouchPosition(gTouchInput)[1];
  if (y < BOARD_ROWS_TOP || y > BOARD_ROWS_BOTTOM)
    return;
  int row = button->id - BOARD_ROW_BUTTON_ID;
  row += (board->scrollY / BOARD_ROW_GROUP_PIXELS) * BOARD_ROW_GROUP;
  if (row == board->selectedRow || row >= board->threadCount)
    return;
  volatile u8 *states = gBoardThreadStates;
  board->threadNew[gSaveManager.record.threadOrder[board->selectedRow]] = 0;
  board->selectedRow = row;
  board->selectedThread = gSaveManager.record.threadOrder[row];
  if (!states[board->selectedThread])
    return;
  PlaySoundEffect(board->base.sounds[0], BOARD_SOUND_SELECT);
  MoveWidgetToAbsolutePositionAlt(&board->cursor, 120,
                                  button->y - (board->cursorList.y - board->rowList.y), 8, 4);
  if (states[board->selectedThread] == BOARD_THREAD_UNREAD) {
    states[board->selectedThread] = BOARD_THREAD_READ;
    gSaveManagerHigh.dirty = 1;
  }
  board->sequence.next = BOARD_STEP_CHANGE_THREAD;
  board->detailFrames = BOARD_DETAIL_FRAMES;
  board->detailFrom = board->detailY;
  board->detailTo = BOARD_DETAIL_HIDDEN_Y;
}
