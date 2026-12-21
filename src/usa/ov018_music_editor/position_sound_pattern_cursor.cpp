
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern int gArrangementHighlightedSlot;     /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gArrangementSelectedSlot;     /* selected slot */
int IsArrangementHighlighting(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int);
void ClearMotion(u8 *), SetMotionOffset(MusicWidget *, short, short),
    MoveDisplayObjectTo(MusicWidget *, short, short, int, int);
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
    ClearMotion(scene->widgets[ARRANGE_SLOT_CURSOR].motion);
    scene->widgets[ARRANGE_SLOT_CURSOR].x = x;
    scene->widgets[ARRANGE_SLOT_CURSOR].y = y;
    SetMotionOffset(&scene->widgets[ARRANGE_SLOT_CURSOR], 0, 0);
    ClearMotion(scene->widgets[ARRANGE_DROP_MARKER].motion);
    scene->widgets[ARRANGE_DROP_MARKER].x = x + 10;
    scene->widgets[ARRANGE_DROP_MARKER].y = y;
    SetMotionOffset(&scene->widgets[ARRANGE_DROP_MARKER], 0, 0);
  } else
    MoveDisplayObjectTo(&scene->widgets[ARRANGE_SLOT_CURSOR], x, y, 8, 4);
}
