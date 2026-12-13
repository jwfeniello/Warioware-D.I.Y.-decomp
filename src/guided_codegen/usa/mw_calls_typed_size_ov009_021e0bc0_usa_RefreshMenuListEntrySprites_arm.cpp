/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshThreadRows ov009_021e0bc0_usa_RefreshMenuListEntrySprites
#define SetControlVisibility target_0200ea20
#define gSaveManager target_021a2d24
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueCanvasToVram target_01ff87cc
#define SetEntryAnimation target_02011960
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
#include "wwdiy/message_board.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *, short),
    QueueCanvasToVram(CanvasSurface *, int, int), SetEntryAnimation(MenuSprite *, int, int);
int GetSpriteTileNumber(u8 *);
}

/* Refreshes the thread rows for the scroll position (every frame, from
 * UpdateMenuListScroll): the list's end marks, then for the 20 row sprites
 * starting at row (scrollY / 171) * 9: the title image, the row number,
 * the thread icon and the "new" mark of the thread there; sprites past
 * the last thread (and 16-19) are hidden. */
extern "C" void RefreshThreadRows(MessageBoard *board) {
  int offset = board->scrollY;
  int group = offset / BOARD_ROW_GROUP_PIXELS;
  if (offset > 16)
    SetControlVisibility(&board->listTopEnd, 0);
  else
    SetControlVisibility(&board->listTopEnd, 1);
  if (board->scrollY < (board->threadCount - BOARD_PAGE_ROWS) * BOARD_ROW_HEIGHT - 16)
    SetControlVisibility(&board->listBottomEnd, 0);
  else
    SetControlVisibility(&board->listBottomEnd, 1);
  for (int i = 0; i < BOARD_ROW_SPRITES; i++) {
    int row = i + group * BOARD_ROW_GROUP;
    if (i > BOARD_ROWS_DRAWN - 1 || row >= board->threadCount) {
      SetControlVisibility(&board->rowSprites[BOARD_ROW_TITLE + i], 0);
      SetControlVisibility(&board->rowSprites[BOARD_ROW_NUMBER + i], 0);
      SetControlVisibility(&board->rowSprites[BOARD_ROW_ICON + i], 0);
      SetControlVisibility(&board->rowSprites[BOARD_ROW_NEW + i], 0);
    } else if (row < BOARD_THREADS) {
      int thread = gSaveManager[row + BOARD_SAVE_THREAD_ORDER];
      MenuSprite *title = &board->rowSprites[BOARD_ROW_TITLE + i];
      /* The image's address is computed from the byte address of the
       * array: &board->titleImages[thread] compiles differently. */
      QueueCanvasToVram((CanvasSurface *)((u8 *)board->titleImages + thread * sizeof(CanvasSurface)), 24,
                      GetSpriteTileNumber(title->image) * SCENE_OBJ_TILE_BYTES);
      SetControlVisibility(title, 1);
      MenuSprite *number = &board->rowSprites[BOARD_ROW_NUMBER + i];
      SetControlVisibility(number, 1);
      SetSpriteAnimationIndex(number->image, row + 33);
      MenuSprite *icon = &board->rowSprites[BOARD_ROW_ICON + i];
      SetControlVisibility(icon, 1);
      if (board->titleDrawn[thread]) {
        SetEntryAnimation(icon, 0, board->titleIcons[thread]);
        if (board->threadNew[thread])
          SetControlVisibility(&board->rowSprites[BOARD_ROW_NEW + i], 1);
        else
          SetControlVisibility(&board->rowSprites[BOARD_ROW_NEW + i], 0);
      }
    }
  }
}
