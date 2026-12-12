/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorControlAnimation_021ea67c ov019_021ea67c_usa_UpdateEditorControlAnimation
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
extern "C" void UpdateEditorControlAnimation_021ea67c(u8 *editor) {
  CopyTilemapRectangle(target_021a0b20, 4, 7, 24, 16, editor + 0x2924, 0, 0);
  if (*(int *)(editor + 0xf37c) >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    *(int *)(editor + 0x2b840) = 0;
    *(int *)(editor + 0x2b844) = 0;
    UpdateEditorAnimationE8(editor + 0xf448);
    SetWidgetPosition(editor + 0xf5b8, (short)(*(int *)(editor + 0x2b840) / 4096),
                    (short)(*(int *)(editor + 0x2b844) / 4096));
    SetControlVisibility(editor + 0xf370, 1);
    *(int *)(editor + 0xf37c) = 0;
    MemberCallbackRecord p = {target_0220b5e0[194].functionAddress,
                              target_0220b5e0[194].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf3cc) = p;
    ((EditorControl *)(editor + 0xf370))->setState(0);
  }
}
