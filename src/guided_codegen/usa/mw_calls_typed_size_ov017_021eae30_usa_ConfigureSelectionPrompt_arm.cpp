/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021eae30 ov017_021eae30_usa_ConfigureSelectionPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
#define ClosePromptAndRestoreState target_021eca38
#define SetControlVisibility target_0200ea20
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void ClosePromptAndRestoreState(u8 *), SetControlVisibility(u8 *, int);
}
extern "C" void ConfigureSelectionPrompt_021eae30(u8 *editor,
                                                            u8 *control) {
  if (FinishGraphicsToolStep_021f4ea4(editor))
    return;
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SizePromptToText(editor, editor + 0x2b00,
                  GetMessageString(gMessageBank, 0xe0002), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord a, b;
  b = target_02202600[44];
  b.encodedThisAdjustment -= 112;
  a = target_02202600[45];
  a.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, a, b, target_020bfc00, target_020bfc00,
                  target_020bfc00);
  ClosePromptAndRestoreState(editor);
  for (int i = 0; i < 2; i++)
    SetControlVisibility(editor + 0x1cab0 + i * 0x170, 0);
}
