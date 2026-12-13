/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawOutlinedText main_02042c28_usa_parameter_types
#define DrawOrientedText target_020175e4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

extern void DrawOrientedText(SceneTextCanvas *canvas, int x, int y, int color, int flags, const char *text);

/* NNSi_G2dTextCanvasDrawText flags: centred on x, drawn down from y, lines
 * aligned right (NNS_G2D_HORIZONTALORIGIN_CENTER | VERTICALORIGIN_TOP |
 * HORIZONTALALIGN_RIGHT). */
#define LABEL_TEXT_FLAGS 0x412

/* Draws a label's text at (x, y) in `color`; with `outlined` it first draws
 * it one pixel up, left, right and down in `outlineColor`. Nothing without
 * a canvas or a text. */
void DrawOutlinedText(CreationCase *box, SceneTextCanvas *canvas, const char *text, int x, int y, u8 color,
                  u8 outlined, u8 outlineColor)
{
  unsigned int outline;

  if (canvas != 0 && text != 0) {
    if (outlined != '\0') {
      outline = (unsigned int)outlineColor;
      DrawOrientedText(canvas, x, y + -1, outline, LABEL_TEXT_FLAGS, text);
      DrawOrientedText(canvas, x + -1, y, outline, LABEL_TEXT_FLAGS, text);
      DrawOrientedText(canvas, x + 1, y, outline, LABEL_TEXT_FLAGS, text);
      DrawOrientedText(canvas, x, y + 1, outline, LABEL_TEXT_FLAGS, text);
    }
    DrawOrientedText(canvas, x, y, (unsigned int)color, LABEL_TEXT_FLAGS, text);
  }
  return;
}
