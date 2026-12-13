/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScaleInFontHintIcon ov017_021eeafc_usa_indexed_structs
#define UpdateSpriteImageMatrix target_0200a90c
#define LinearInterpolate target_0200c4b8
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern int LinearInterpolate();
extern void UpdateSpriteImageMatrix();
extern void SetControlVisibility();

/* Per-frame callback of the hint icon (fontWidgets[FONT_HINT_ICON]), set
 * by DrawGraphicsEditorHintText when the hint text ends: the icon is shown
 * from timer 12 (timer >> 12) on, and words 3 and 4 of its sprite image
 * (probably the x and y scale, 4.12 fixed point) are interpolated from
 * 0x2000 to 0x1000 over the next 8, then passed to UpdateSpriteImageMatrix. */
void  ScaleInFontHintIcon(GraphicsEditor *editor)
{
  int time;
  int scale;

  time = editor->fontWidgets[FONT_HINT_ICON].timer >> 12;
  SetControlVisibility(&editor->fontWidgets[FONT_HINT_ICON], time - 12 >= 0);
  if ( time - 12 >= 0 )
  {
    scale = LinearInterpolate(time - 12, 0, 8, 0x2000, 4096);
    if ( time - 12 >= 8 )
      scale = 4096;
    u32 *image = (u32 *)editor->fontWidgets[FONT_HINT_ICON].image;
    image[3] = scale;
    image[4] = scale;
    UpdateSpriteImageMatrix(image);
  }
}
