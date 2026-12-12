/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsTool_021e9d64 ov017_021e9d64_usa_ActivateGraphicsTool
#define GetGraphicsToolPaletteOffset target_021f5de8
#define LoadTwoResources target_0200136c
#define InitCanvasEffectBuffers target_020152f8
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
#define ActivateButtonAndPlaySound target_02037bd4
#define CheckGraphicsToolRestriction target_021f5f7c
#define ApplyGraphicsSelection target_021f1dd4
#define SaveCanvasUndoSnapshot target_021f1a80
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c88;
int GetGraphicsToolPaletteOffset(u8 *);
extern u8 target_022052c4[], target_0220550c[];
void LoadTwoResources(u8 *), InitCanvasEffectBuffers(u8 *, int, u8 *);
}
extern "C" void ActivateGraphicsTool_021e9d64(u8 *editor,
                                                        u8 *control) {
  if (FinishGraphicsToolStep_021f4ea4(editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  IsIdle(8, *(u8 **)context);
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  if (CheckGraphicsToolRestriction(editor))
    return;
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  SaveCanvasUndoSnapshot(editor);
  AnimatePromptTextFromTable(editor, control, 0, 1000);
  editor[0x1cda1] = 1;
  LoadTwoResources(target_022052c4);
  int value = GetGraphicsToolPaletteOffset(editor);
  InitCanvasEffectBuffers(editor + 0x1ce40 + target_021a2c88 * 256 +
                      *(int *)(editor + 0x1dd40) * 128,
                  value, target_0220550c);
  {
    MemberCallbackRecord p = {target_02202600[59].functionAddress,
                              target_02202600[59].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x94) = p;
  }
}
