/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDescriptionBalloon ov019_021f8fe4_usa_loadtypes
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
#define gDescriptionBalloonWidths target_022089d0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* Width of the balloon of each kind, in pixels (20, 36, 180). */
extern int gDescriptionBalloonWidths[];
extern void SetControlVisibility(EditorControl *, s32);
extern void SetEntryAnimation(EditorControl *, s32, s32);

#define BALLOON_WIDTH(kind) gDescriptionBalloonWidths[kind]
#define SCREEN_HEIGHT 192

/* Shows the description balloon of kind `kind` (animation `kind`) with
 * its left edge at x: control118C8 at (x + width / 2, y) and control11B10
 * at the same x and y - 192 (probably the part on the other screen).
 * Clears imageF4 of both. */
void ShowDescriptionBalloon(MicrogameEditor *editor, short x, short y, int kind)
{
  s32 centerX;

  SetControlVisibility(&editor->control118C8, 1);
  SetEntryAnimation(&editor->control118C8, 0, kind);
  centerX = x + (BALLOON_WIDTH(kind) / 2);
  editor->control118C8.x = centerX;
  editor->control118C8.y = y;
  SetControlVisibility(&editor->control11B10, 1);
  SetEntryAnimation(&editor->control11B10, 0, kind);
  editor->control11B10.x = centerX;
  editor->control11B10.y = y - SCREEN_HEIGHT;
  editor->control118C8.imageF4 = 0;
  editor->control11B10.imageF4 = 0;
}
