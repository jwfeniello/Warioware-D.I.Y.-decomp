/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021ea6e4 ov017_021ea6e4_usa_ConfigureSelectionPrompt
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ClosePromptAndRestoreState target_021eca38
#define SetWidgetTextFromTable target_02037c78
#define SetControlPositionAndRefresh target_0200ef44
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ClosePromptAndRestoreState(u8 *), SetControlVisibility(u8 *, int),
    SetWidgetTextFromTable(u8 *, u8 *, int), SetControlPositionAndRefresh(u8 *, short, short),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_02202600[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ConfigureSelectionPrompt_021ea6e4(u8 *editor,
                                                            u8 *control) {
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  ActivateButtonAndPlaySound(editor, control, 0, *(int *)(editor + 0x1de34) * 2 + 1, 0);
  SetWidgetTextFromTable(editor, editor + 0x13240 + *(int *)(editor + 0x1de34) * 0x170,
                  0);
  *(int *)(editor + 0x1cdb4) = *(int *)(editor + 0x1de34);
  SetSelectionPromptLayout(editor, 3, 3, 26, 18, 6, 4, 20, 2, editor + 0x2b00,
                  GetMessageString(gMessageBank, 0xe0007), 512, 4, 1, 2, 98,
                  99);
  ConfigurePromptWindow_0203812c(editor, editor + 0x13168, panelCallback(57),
                  panelCallback(120), panelCallback(60), target_020bfc00);
  SetControlVisibility(editor + 0x13dc0, 0);
  *(MemberCallbackRecord *)(editor + 0x13e64) = target_020bfc00;
  SetControlVisibility(editor + 0x13c50, 0);
  *(MemberCallbackRecord *)(editor + 0x13cac) = target_020bfc00;
  ClosePromptAndRestoreState(editor);
  u8 *button = editor + 0x13240 + *(int *)(editor + 0x1de34) * 0x170;
  SetControlPositionAndRefresh(editor + 0x13ae0, *(short *)(button + 20),
                  *(short *)(button + 22));
}
