/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSoundPatternCursor ov018_021f3460_usa_PositionSoundPatternCursor
#define GetArrangementBarY target_021f44b0
#define gArrangementLayoutX target_0220b5de
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define gArrangementHighlightedSlot target_021a2bf4
#define gArrangementSelectedSlot target_021a2bfc
#define IsArrangementHighlighting target_021f7928
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern int gArrangementHighlightedSlot;     /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gArrangementSelectedSlot;     /* selected slot */
int IsArrangementHighlighting(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int);
void UpdateAnimationTimer(u8 *), SetWidgetPosition(MusicWidget *, short, short),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, int, int);
}

/* Moves the slot cursor (widgets[ARRANGE_SLOT_CURSOR]) to the bar of the
 * selected slot, or of the highlighted one in ARRANGE_HIGHLIGHTING
 * (GetArrangementBarY returns the bar's y). With `immediate` it places the
 * cursor there at once and the drop marker 10 px to the right, resetting
 * both motions; otherwise the cursor slides there. */
extern "C" void PositionSoundPatternCursor(ArrangementScene *scene, int immediate) {
  short x, y;
  if (IsArrangementHighlighting(scene)) {
    int index = gArrangementHighlightedSlot;
    x = gArrangementLayoutX[(index + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS];
    y = GetArrangementBarY(scene, index);
  } else {
    int index = gArrangementSelectedSlot;
    x = gArrangementLayoutX[(index + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS];
    y = GetArrangementBarY(scene, index);
  }
  if (immediate) {
    UpdateAnimationTimer(scene->widgets[ARRANGE_SLOT_CURSOR].motion);
    scene->widgets[ARRANGE_SLOT_CURSOR].x = x;
    scene->widgets[ARRANGE_SLOT_CURSOR].y = y;
    SetWidgetPosition(&scene->widgets[ARRANGE_SLOT_CURSOR], 0, 0);
    UpdateAnimationTimer(scene->widgets[ARRANGE_DROP_MARKER].motion);
    scene->widgets[ARRANGE_DROP_MARKER].x = x + 10;
    scene->widgets[ARRANGE_DROP_MARKER].y = y;
    SetWidgetPosition(&scene->widgets[ARRANGE_DROP_MARKER], 0, 0);
  } else
    MoveWidgetToAbsolutePositionAlt(&scene->widgets[ARRANGE_SLOT_CURSOR], x, y, 8, 4);
}
