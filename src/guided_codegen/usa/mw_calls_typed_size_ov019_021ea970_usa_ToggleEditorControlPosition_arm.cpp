/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorControlPosition ov019_021ea970_usa_ToggleEditorControlPosition
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" void ToggleEditorControlPosition(u8 *editor) {
  if (*(int *)(editor + 0xf7f4) >= 0x10000 && *(int *)(editor + 0xfc94)) {
    editor[0xfe11] = !editor[0xfe11];
    MemberCallbackRecord p = {target_0220b5e0[189].functionAddress,
                              target_0220b5e0[189].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf844) = p;
    ((EditorControl *)(editor + 0xf7e8))->setState(0);
  }
}
