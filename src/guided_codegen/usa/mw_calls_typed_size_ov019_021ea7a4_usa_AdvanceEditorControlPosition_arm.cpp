/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorControlPosition ov019_021ea7a4_usa_AdvanceEditorControlPosition
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern u8 target_021a0b20[];
void FillTileRect_02008ec0(u8 *, int, int, int, int, int);
}
extern "C" void AdvanceEditorControlPosition(u8 *editor) {
  if (*(int *)(editor + 0xf7f4) >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    if (*(int *)(editor + 0x2b730) == 24 &&
        (*(int *)(editor + 0x2b810) == 0 || *(int *)(editor + 0x2b810) == 2))
      *(int *)(editor + 0xfc94) = 1;
    *(int *)(editor + 0xf7f4) = 0;
    MemberCallbackRecord p = {target_0220b5e0[192].functionAddress,
                              target_0220b5e0[192].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf844) = p;
    ((EditorControl *)(editor + 0xf7e8))->setState(0);
  }
}
