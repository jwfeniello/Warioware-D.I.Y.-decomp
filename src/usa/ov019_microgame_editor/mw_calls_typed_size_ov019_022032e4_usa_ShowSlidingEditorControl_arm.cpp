/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSlidingEditorControl_022032e4 ov019_022032e4_usa_ShowSlidingEditorControl
#define gMicrogameEditorCallbacks target_0220b5e0
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
#define InvokeWidgetCallback target_0200e814
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void PlaceDisplayObject(EditorPanel *, short x, short y),
    MoveDisplayObjectTo(EditorPanel *, short x, short y, int, int),
    InvokeWidgetCallback(EditorPanel *), SetControlVisibility(EditorPanel *, int);
}
/* Each callback taken from the table is made a member of the scene
 * control at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */

/* Slides `panel` in to (0, 0): it starts 256 pixels to the right (left
 * with `reverse`) when `horizontal` is set, else 192 pixels above (below
 * with `reverse`); MoveDisplayObjectTo arguments 8, 4. Its
 * onUpdate becomes callback 45 and its onFinish callback 44; then it is
 * shown and its callback run (InvokeWidgetCallback). */
extern "C" void ShowSlidingEditorControl_022032e4(MicrogameEditor *editor, EditorPanel *panel,
                                                  int reverse, int horizontal) {
  if (horizontal)
    PlaceDisplayObject(panel, (short)(reverse ? -256 : 256), 0);
  else
    PlaceDisplayObject(panel, 0, (short)(reverse ? 0 + 192 : 0 - 192));
  MoveDisplayObjectTo(panel, 0, 0, 8, 4);
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[45].functionAddress,
                              gMicrogameEditorCallbacks[45].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onUpdate = p;
  }
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[44].functionAddress,
                              gMicrogameEditorCallbacks[44].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onFinish = p;
  }
  SetControlVisibility(panel, 1);
  InvokeWidgetCallback(panel);
}
