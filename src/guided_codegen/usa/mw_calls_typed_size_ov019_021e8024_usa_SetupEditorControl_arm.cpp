/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupEditorControl_021e8024 ov019_021e8024_usa_SetupEditorControl
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), PlaySoundEffectAlt(u8 *, int);
}
extern "C" void SetupEditorControl_021e8024(u8 *editor, int mode) {
  ActivateButtonAndPlaySound(editor, mode, 0, 1, 0);
  ShowControlWithParams(editor + 0x2b1d8, 2, 16, 1, 1);
  MemberCallbackRecord p = {target_0220b5e0[106].functionAddress,
                            target_0220b5e0[106].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + 0x2b28c) = p;
  PlaySoundEffectAlt(editor + 0x29e8, 16);
}
