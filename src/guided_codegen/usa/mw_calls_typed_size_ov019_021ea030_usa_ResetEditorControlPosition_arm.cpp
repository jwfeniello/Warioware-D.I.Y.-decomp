/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorControlPosition ov019_021ea030_usa_ResetEditorControlPosition
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" void ResetEditorControlPosition(u8 *editor) {
  *(int *)(editor + 0xf6b0) = 0;
  if (*(int *)(editor + 0xf37c) >= 0x8000) {
    *(int *)(editor + 0xf37c) = 0;
    MemberCallbackRecord p = {target_0220b5e0[201].functionAddress,
                              target_0220b5e0[201].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf3cc) = p;
    ((EditorControl *)(editor + 0xf370))->setState(0);
    editor[0xf7bc] = 0;
  }
}
