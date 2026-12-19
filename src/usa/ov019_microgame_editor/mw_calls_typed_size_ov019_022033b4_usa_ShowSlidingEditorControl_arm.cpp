/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSlidingEditorControl_022033b4 ov019_022033b4_usa_ShowSlidingEditorControl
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

/* As ShowSlidingEditorControl_022032e4, but the panel ends at (-12, y)
 * with y the list scroll (-listScrollTarget x 8), starting from x 256 /
 * -256 at that y or from x -12 at y -/+ 192; onUpdate callback 104,
 * onFinish callback 101. */
extern "C" void ShowSlidingEditorControl_022033b4(MicrogameEditor *editor, EditorPanel *panel,
                                                  int reverse, int horizontal) {
  short y = -editor->listScrollTarget * 8;
  if (horizontal)
    PlaceDisplayObject(panel, (short)(reverse ? -256 : 256), y);
  else
    PlaceDisplayObject(panel, -12, (short)(reverse ? y + 192 : y - 192));
  MoveDisplayObjectTo(panel, -12, y, 8, 4);
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[104].functionAddress,
                              gMicrogameEditorCallbacks[104].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onUpdate = p;
  }
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[101].functionAddress,
                              gMicrogameEditorCallbacks[101].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onFinish = p;
  }
  SetControlVisibility(panel, 1);
  InvokeWidgetCallback(panel);
}
