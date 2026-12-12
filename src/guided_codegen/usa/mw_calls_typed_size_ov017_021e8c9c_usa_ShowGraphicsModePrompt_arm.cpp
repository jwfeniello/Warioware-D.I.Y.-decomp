/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsModePrompt ov017_021e8c9c_usa_ShowGraphicsModePrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define UpdateAnimationTimer target_0200d814
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClosePromptAndRestoreState target_021eca38
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetWidgetTextFromTable(u8 *, u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    UpdateAnimationTimer(u8 *), SetSpriteAnimationIndex(u8 *, short), ClosePromptAndRestoreState(u8 *);
}
extern "C" void ShowGraphicsModePrompt(u8 *editor,
                                                          u8 *control) {
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  int message;
  switch (*(short *)(editor + 0x2c62)) {
  case 6:
    ActivateButtonAndPlaySound(editor, control, 0, 3, 0);
    SetWidgetTextFromTable(editor, control, 1);
    *(int *)(editor + 0x1cdb4) = editor[122392];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122396);
    message = GetMessageString(gMessageBank, 917510);
    break;
  case 7:
    ActivateButtonAndPlaySound(editor, control, 0, 5, 0);
    SetWidgetTextFromTable(editor, control, 2);
    *(int *)(editor + 0x1cdb4) = editor[122412];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122416);
    message = GetMessageString(gMessageBank, 917508);
    break;
  default:
    ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
    SetWidgetTextFromTable(editor, control, 0);
    *(int *)(editor + 0x1cdb4) = editor[122364];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122368);
    message = GetMessageString(gMessageBank, 917509);
    break;
  }
  SetSelectionPromptLayout(editor, 7, 4, 18, 16, 8, 6, 16, 2, editor + 0x2b00, message,
                  512, 0, 1, 2, 11, 12);
  MemberCallbackRecord p22, p139;
  p139 = target_02202600[139];
  p139.encodedThisAdjustment -= 112;
  p22 = target_02202600[22];
  p22.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, editor + 0x115d8, p22, p139, target_020bfc00,
                  target_020bfc00);
  ClosePromptAndRestoreState(editor);
  UpdateAnimationTimer(editor + 0xdd2c);
  UpdateAnimationTimer(editor + 0x119b4);
  SetSpriteAnimationIndex(editor + 0x11a58, *(short *)(editor + 0xde48));
}
