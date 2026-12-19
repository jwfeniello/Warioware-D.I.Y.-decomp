/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideEditorControl_02202ecc ov019_02202ecc_usa_SlideEditorControl
#define gMicrogameEditorCallbacks target_0220b5e0
#define MoveDisplayObjectTo target_0200f084
#define gScreens target_020c94f4
#define PlaceDisplayObject target_0200ef44
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
}
/* Background layer settings (data_020c94f4); +0xB4 is the main-screen
 * scroll x. */
struct BackgroundSettings {
  u8 pad[0xb4];
  int mainScrollX;
};
extern "C" {
extern BackgroundSettings gScreens;
void PlaceDisplayObject(EditorPanel *, short x, short y),
    MoveDisplayObjectTo(EditorPanel *, short x, short y, int, int);
}
/* Each callback taken from the table is made a member of the scene
 * control at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */

/* Starts sliding `panel` out to the left: puts it at x = -(main-screen
 * scroll x) and y = -listScrollTarget x 8 (the list scroll) and moves it
 * to x - 256 (MoveDisplayObjectTo arguments 7, 2). Its
 * onUpdate becomes callback 57 and its onFinish callback 56. */
extern "C" void SlideEditorControl_02202ecc(MicrogameEditor *editor, EditorPanel *panel) {
  short x = -gScreens.mainScrollX;
  short y = -editor->listScrollTarget * 8;
  PlaceDisplayObject(panel, x, y);
  MoveDisplayObjectTo(panel, (short)(x - 256), y, 7, 2);
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[57].functionAddress,
                              gMicrogameEditorCallbacks[57].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onUpdate = p;
  }
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[56].functionAddress,
                              gMicrogameEditorCallbacks[56].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onFinish = p;
  }
}
