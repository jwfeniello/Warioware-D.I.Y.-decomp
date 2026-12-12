/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsTool_021e9c0c ov017_021e9c0c_usa_ActivateGraphicsTool
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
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
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void ActivateGraphicsTool_021e9c0c(u8 *editor,
                                                        u8 *control) {
  if (FinishGraphicsToolStep_021f4ea4(editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  IsIdle(7, *(u8 **)context);
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  if (CheckGraphicsToolRestriction(editor))
    return;
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  SaveCanvasUndoSnapshot(editor);
  AnimatePromptTextFromTable(editor, control, 0, 1000);
  editor[0x1cda1] = 1;
  {
    MemberCallbackRecord p = {target_02202600[14].functionAddress,
                              target_02202600[14].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x94) = p;
  }
  SetControlVisibility(editor + 0x1cab0, 1);
  SetSpriteAnimationIndex(editor + 0x1cb78, 105);
  *(short *)(editor + 0x1cc34) = 128;
  *(short *)(editor + 0x1cc36) = 192;
  SetControlVisibility(editor + 0x1cc20, 1);
  u8 *owner = editor;
  if (owner)
    owner += 56;
  *(u8 **)(editor + 0x1cc78) = owner;
  {
    MemberCallbackRecord p = {target_02202600[7].functionAddress,
                              target_02202600[7].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x1cc7c) = p;
  }
  SetSpriteAnimationIndex(editor + 0x1cce8, 105);
}
