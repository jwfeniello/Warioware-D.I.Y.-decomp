/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchGraphicsSelectionSlot ov017_021eeb70_usa_SwitchGraphicsSelectionSlot
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
#define PlaySoundEffect target_02005ba4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c94;
void CopyCanvasLayerBuffer(u8 *, u8 *), GetSpriteTileOffsetForEngine(u8 *),
    PlaySoundEffect(u8 *, int);
}
extern "C" void SwitchGraphicsSelectionSlot(u8 *editor,
                                                               u8 *control) {
  AnimatePromptTextFromTable(editor, control, editor[0x1cda4] ? 1 : 2, 0);
  {
    MemberCallbackRecord p = {target_02202600[124].functionAddress,
                              target_02202600[124].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xa4) = p;
  }
  *(int *)(editor + 0x1dd40) = !*(int *)(editor + 0x1dd40);
  if (target_021a2c94 == 1) {
    for (int i = 0; i < 4; ++i) {
      CopyCanvasLayerBuffer(editor + 0x1d440 + i * 128,
                      editor + 0x1ce40 + i * 256 +
                          *(int *)(editor + 0x1dd40) * 128);
      GetSpriteTileOffsetForEngine(editor + 0x1ce04 + i * 12);
    }
  }
  PlaySoundEffect(editor + 0x2b64, editor[0x1cda4] ? 15 : 16);
}
