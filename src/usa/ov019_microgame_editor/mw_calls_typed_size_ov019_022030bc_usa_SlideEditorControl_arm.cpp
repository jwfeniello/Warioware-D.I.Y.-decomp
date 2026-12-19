/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideEditorControl_022030bc ov019_022030bc_usa_SlideEditorControl
#define gMicrogameEditorCallbacks target_0220b5e0
#define gScreens target_020c94f4
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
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

/* Starts sliding `panel` away: puts it at x = -(main-screen scroll x),
 * y 0, and moves it 256 pixels right when `horizontal` is set, else 192
 * pixels up (arguments 8, 2). Its onUpdate becomes callback 112 and its
 * onFinish callback 116. */
extern "C" void SlideEditorControl_022030bc(MicrogameEditor *editor, EditorPanel *panel,
                                                      int horizontal) {
  short x = -gScreens.mainScrollX;
  short y = 0;
  PlaceDisplayObject(panel, x, y);
  MoveDisplayObjectTo(panel, (short)(horizontal ? x + 256 : x),
                  (short)(horizontal ? y : y - 192), 8, 2);
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[112].functionAddress,
                              gMicrogameEditorCallbacks[112].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onUpdate = p;
  }
  {
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[116].functionAddress,
                              gMicrogameEditorCallbacks[116].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&panel->onFinish = p;
  }
}
