/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorControl ov019_021f03ec_usa_PositionEditorControl
#define ResetEditorDragCursor target_022011e0
#define ApplySpriteOnce target_02005bbc
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void ResetEditorDragCursor(u8 *, int), ApplySpriteOnce(u8 *, int);
}
extern "C" void PositionEditorControl(u8 *editor,
                                                         u8 *control) {
  {
    MemberCallbackRecord p = {target_0220b5e0[79].functionAddress,
                              target_0220b5e0[79].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x74) = p;
  }
  ResetEditorDragCursor(editor, !(((unsigned)editor[0x1f448] << 28) >> 31));
  ApplySpriteOnce(editor + 0x29e0, 47);
}
