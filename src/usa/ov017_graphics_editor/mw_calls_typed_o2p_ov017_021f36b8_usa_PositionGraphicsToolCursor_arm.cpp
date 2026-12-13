/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceGlyphMark ov017_021f36b8_usa_PositionGraphicsToolCursor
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

/* The text tool's counterpart of PositionGraphicsToolCursor_021f3650:
 * moves pageItemMark onto the chosen glyph's button and shows it only while
 * the glyph's page is the one shown. */
extern "C" void PlaceGlyphMark(GraphicsEditor *editor) {
  int index = editor->textItem;
  short x = target_02200a6a[index * 32] + 128;
  short y = target_02200a6c[index * 32] + 16;
  XY p = {x, y};
  *(XY *)&editor->pageItemMark.x = p;
  SetControlVisibility(&editor->pageItemMark, editor->textPage == editor->textItemPage);
}
