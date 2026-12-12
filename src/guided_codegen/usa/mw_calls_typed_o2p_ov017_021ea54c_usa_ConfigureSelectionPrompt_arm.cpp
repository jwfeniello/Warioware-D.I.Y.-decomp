/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021ea54c ov017_021ea54c_usa_ConfigureSelectionPrompt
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
void ClosePromptAndRestoreState(u8 *), SetWidgetTextFromTable(u8 *, u8 *, int),
    SetControlPositionAndRefresh(u8 *, short, short),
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
extern "C" void ConfigureSelectionPrompt_021ea54c(u8 *editor,
                                                            u8 *control) {
  ApplyGraphicsSelection(editor);
  FinishGraphicsToolStep_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
  *(int *)(editor + 0x1cdb4) = editor[0x1de3c];
  SetSelectionPromptLayout(editor, 5, 5, 22, 14, 6, 7, 20, 2, editor + 0x2b00,
                  GetMessageString(gMessageBank, 0xe0012), 512, 0, 1, 2, 95,
                  96);
  ConfigurePromptWindow_0203812c(editor, editor + 0x11b00, panelCallback(66),
                  panelCallback(136), target_020bfc00, target_020bfc00);
  ClosePromptAndRestoreState(editor);
  u8 *button = editor + 0x11bd8 + (editor[0x1de3c] - 1) * 0x170;
  SetControlPositionAndRefresh(editor + 0x12ff8, *(short *)(button + 20),
                  *(short *)(button + 22));
}
