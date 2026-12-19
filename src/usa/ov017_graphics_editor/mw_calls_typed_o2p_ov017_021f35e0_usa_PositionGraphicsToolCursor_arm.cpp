/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceColorMark ov017_021f35e0_usa_PositionGraphicsToolCursor
#define SetControlVisibility target_0200ea20
#define PlaceColorMark_data_02200d2a target_02200d2a
#define PlaceColorMark_data_02200d2c target_02200d2c
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
void SetControlVisibility(GraphicsWidget *, int);
/* x and y in the layout table of the colour buttons, 0x40 bytes a button. */
extern short PlaceColorMark_data_02200d2a[], PlaceColorMark_data_02200d2c[];
extern short gGraphicsEditColor; /* the drawing colour, probably */
extern int gGraphicsColorPage;   /* its colour page */
}
struct XY {
  short x, y;
};

/* Moves colorMark, the mark of the chosen colour, onto that colour's
 * button and shows it only while the colour's page is the one shown. */
extern "C" void PlaceColorMark(GraphicsEditor *editor) {
  int index = gGraphicsEditColor;
  short x = PlaceColorMark_data_02200d2a[index * 32] + 128;
  short y = PlaceColorMark_data_02200d2c[index * 32] + 16;
  XY p = {x, y};
  *(XY *)&editor->colorMark.x = p;
  SetControlVisibility(&editor->colorMark, editor->optionPage == gGraphicsColorPage);
}
