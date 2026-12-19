/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordList ov007_021e2c84_usa_Function
#define InterpolateQuadraticOut target_0200c558
#define MoveDisplayObjectTo target_0200f084
#define AssignVisibleRecordRows target_021e3360
#define DrawRecordListRow target_021e3cb0
#define _s32_div_f target_020b3f68
#define UpdateRecordList_data_021e6300 target_021e6300
#define UpdateRecordList_data_021e6500 target_021e6500
#define UpdateRecordList_data_021e6600 target_021e6600
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
#include "wwdiy/record_player.h"

extern "C" int InterpolateQuadraticOut(int, int, int, int, int);
extern "C" void AssignVisibleRecordRows(RecordPlayer *);
extern "C" void MoveDisplayObjectTo(void *, int, int, int, int);
extern "C" void DrawRecordListRow(RecordPlayer *, int);
extern "C" int _s32_div_f(int, int);
/* gRecordListLayout and symbols inside it: UpdateRecordList_data_021e6000 is its
 * record 4, _021e6300 record 16, _021e6500 record 24, _021e6600 record 28. */
extern "C" RecordLayout target_021e5f00[];
extern "C" RecordLayout target_021e6000[];
extern "C" RecordLayout UpdateRecordList_data_021e6300[];
extern "C" RecordLayout UpdateRecordList_data_021e6500[];
extern "C" RecordLayout UpdateRecordList_data_021e6600[];

/* Updates the list every frame: moves the scroll toward its target, scrolls
 * the main BG3 background with it, reassigns the row widgets when the first
 * row changed, moves the highlight and the play marker to the current
 * record's row, draws the rows (not in a frame a record was loaded) and
 * places their widgets, each with its settling offset, and places the
 * scroll thumb unless it is being dragged. */
extern "C" void UpdateRecordList(RecordPlayer *player) {
  if (player->scrollFrames != 0) {
    player->scrollFrames--;
    player->scroll = InterpolateQuadraticOut(RECORD_SCROLL_FRAMES - player->scrollFrames, 0,
                                                RECORD_SCROLL_FRAMES, player->scrollFrom,
                                                player->scrollTarget);
  }
  gScreens[SCREEN_MAIN].bgScroll[3][1] = player->scroll % 32 - 0x52;
  int scroll = player->scroll;
  int q = scroll / RECORD_ROW_HEIGHT;
  int m = scroll % RECORD_ROW_HEIGHT;
  if (player->firstRow != q)
    AssignVisibleRecordRows(player);
  player->list[RECORD_LIST_HIGHLIGHT].y =
      (player->order[player->current] - q) * RECORD_ROW_HEIGHT + RECORD_LIST_TOP - m;
  if (player->scrollFrames != 0)
    MoveDisplayObjectTo(&player->list[RECORD_LIST_PLAY_MARKER], RECORD_MARKER_X,
                    (s16)((player->order[player->current] - q) * RECORD_ROW_HEIGHT + RECORD_LIST_TOP - m), 0, 4);
  else
    MoveDisplayObjectTo(&player->list[RECORD_LIST_PLAY_MARKER], RECORD_MARKER_X,
                    (s16)((player->order[player->current] - q) * RECORD_ROW_HEIGHT + RECORD_LIST_TOP - m), 8, 4);

  int idx;
  int b0 = target_021e5f00[RECORD_LIST_ICON].y;
  int b1 = target_021e6000[RECORD_LIST_TENS - 4].y;
  int b2 = target_021e6000[RECORD_LIST_ONES - 4].y;
  int b3 = UpdateRecordList_data_021e6300[RECORD_LIST_TITLE_A - 16].y;
  int b4 = UpdateRecordList_data_021e6500[RECORD_LIST_TITLE_B - 24].y;
  int b5 = UpdateRecordList_data_021e6600[RECORD_LIST_TITLE_C - 28].y;
  for (int i = 0; i < RECORD_ROW_WIDGETS; i++) {
    idx = player->rowItems[i];
    if (player->recordLoaded == 0)
      DrawRecordListRow(player, i);
    int r = InterpolateQuadraticOut(RECORD_SCROLL_FRAMES - player->rowSettleFrames, 0,
                                       RECORD_SCROLL_FRAMES, player->rowOffsets[idx] << 12, 0);
    int off = (r >> 12) - m;
    int d = (player->rowItems[i] - q) * RECORD_ROW_HEIGHT;
    player->list[RECORD_LIST_ICON + i].y = off + (b0 + d);
    player->list[RECORD_LIST_TENS + i * 2].y = off + (b1 + d);
    player->list[RECORD_LIST_ONES + i * 2].y = off + (b2 + d);
    player->list[RECORD_LIST_TITLE_A + i].y = off + (b3 + d);
    player->list[RECORD_LIST_TITLE_B + i].y = off + (b4 + d);
    player->list[RECORD_LIST_TITLE_C + i].y = off + (b5 + d);
  }
  if (player->thumbHeld == 0) {
    for (int j = 0; j < RECORD_THUMB_PIECES; j++)
      player->list[RECORD_LIST_THUMB + j].y = player->thumbPieceY[j];
    player->list[RECORD_LIST_THUMB_TOP].y = player->list[RECORD_LIST_THUMB].y - 2;
    player->list[RECORD_LIST_THUMB_BOTTOM].y = player->list[RECORD_LIST_THUMB + 8].y + 2;
    int r = _s32_div_f(player->scroll << 12, player->scrollMax);
    s16 t = (s16)((r * player->thumbRange) / 4096);
    for (int j = 0; j < RECORD_THUMB_PIECES; j++)
      player->list[RECORD_LIST_THUMB + j].y += t;
    player->list[RECORD_LIST_THUMB_TOP].y += t;
    player->list[RECORD_LIST_THUMB_BOTTOM].y += t;
  }
}
