/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorControlAnimation_021ea85c ov019_021ea85c_usa_UpdateEditorControlAnimation
#define CopyTilemapRectangle target_0200906c
#define FillTileRect_02008ec0 target_02008ec0
#define UpdateEditorAnimationE8 target_02011910
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern u8 target_021a0b20[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    FillTileRect_02008ec0(u8 *, int, int, int, int, int), UpdateEditorAnimationE8(u8 *),
    SetWidgetPosition(u8 *, short, short);
}
extern "C" void UpdateEditorControlAnimation_021ea85c(u8 *editor) {
  CopyTilemapRectangle(target_021a0b20, 4, 7, 24, 16,
                  (((*(int *)(editor + 0xf7f4) / 4096) >> 2) & 1)
                      ? editor + 0x28e8
                      : editor + 0x28fc,
                  0, 0);
  if (*(int *)(editor + 0xf7f4) >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    if (*(int *)(editor + 0x2b730) == 24 &&
        (*(int *)(editor + 0x2b810) == 0 || *(int *)(editor + 0x2b810) == 2))
      *(int *)(editor + 0xfc94) = 1;
    SetControlVisibility(editor + 0xf7e8, 1);
    *(int *)(editor + 0xf7f4) = 0;
    MemberCallbackRecord p = {target_0220b5e0[87].functionAddress,
                              target_0220b5e0[87].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf844) = p;
    ((EditorControl *)(editor + 0xf7e8))->setState(0);
  }
}
