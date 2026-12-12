/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorLayout ov019_021e943c_usa_InitEditorLayout
#define StopSoundHandle_02005be0 target_02005be0
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void StopSoundHandle_02005be0(u8 *, int), PlaySoundEffect(u8 *, int),
    PlaySoundEffectAlt(u8 *, int), ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void InitEditorLayout(u8 *editor) {
  PlaySoundEffectAlt(editor + 0x29e8, 16);
  StopSoundHandle_02005be0(editor + 0x29e0, 0);
  PlaySoundEffect(editor + 0x29d8, 174);
  ShowControlWithParams(editor + 0x2b1d8, 2, 16, 16, 1);
  MemberCallbackRecord p = {target_0220b5e0[205].functionAddress,
                            target_0220b5e0[205].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + 0x2b28c) = p;
}
