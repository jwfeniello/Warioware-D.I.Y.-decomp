/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceStampMark ov017_021f3650_usa_PositionGraphicsToolCursor
#define SetControlVisibility target_0200ea20
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
void SetControlVisibility(GraphicsWidget *, int);
/* x and y in the layout table of the page item buttons, 0x40 bytes a button. */
extern short target_02200a6a[], target_02200a6c[];
}
struct XY {
  short x, y;
};

/* Moves pageItemMark, the mark of the chosen stamp, onto its page item
 * button and shows it only while the stamp's page is the one shown. */
extern "C" void PlaceStampMark(GraphicsEditor *editor) {
  int index = editor->stampItem;
  short x = target_02200a6a[index * 32] + 128;
  short y = target_02200a6c[index * 32] + 16;
  XY p = {x, y};
  *(XY *)&editor->pageItemMark.x = p;
  SetControlVisibility(&editor->pageItemMark, editor->stampPage == editor->stampItemPage);
}
