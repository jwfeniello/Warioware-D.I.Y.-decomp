/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayOutFriendList ov005_021febdc_usa_SetTransferRowCallbacksAndPositions
#define SetSpritePosition_021e3ba4 target_021e3ba4
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" void SetSpritePosition_021e3ba4(u8 *, int, int);
struct Pair {
  Widget widgets[2];
};
/* Fields of the arrays, by offset; indexed members compile differently. */
#define ROW_PRESS 0x9bb0               /* friendRows[0].press */
#define ROW_X 0x9b58
#define ROW_Y 0x9b5a
#define MARK_X 0xa288                  /* friendMarks[0].x */
#define MARK_Y 0xa28a
#define NUMBERS 0xa9a4                 /* friendNumbers */
#define TAB_PRESS 0xe468               /* friendPageTabs[0].press */

/* Lays out the list of friends, which two pages share: in the middle for the
 * roster (`wide`), 32 pixels further left in the Warehouse, where the marks of
 * the friends' crates need room. Sets the press handlers of the five rows and
 * the ten page tabs. */
extern "C" void LayOutFriendList(
    u8 *scene, SceneCallback onTab, SceneCallback onRow, u8 wide) {
  int center = wide ? 128 : 96;
  unsigned offset = center - 128;
  for (int i = 0; i < CENTER_FRIEND_PAGE; i++) {
    *(SceneCallback *)(scene + i * 368 + ROW_PRESS) = onRow;
    *(short *)(scene + i * 368 + ROW_X) = (center);
    short y = *(short *)(scene + i * 368 + ROW_Y);
    *(short *)(scene + i * 368 + MARK_X) = (offset + 77);
    *(short *)(scene + i * 368 + MARK_Y) = y;
    for (int j = 0; j < 2; j++) {
      SetSpritePosition_021e3ba4(((Widget *)((Pair *)(scene + NUMBERS))[i].widgets)[j].data, 0,
                      y);
    }
  }
  for (int i = 0; i < 10; i++)
    *(SceneCallback *)(scene + i * 368 + TAB_PRESS) = onTab;
}
