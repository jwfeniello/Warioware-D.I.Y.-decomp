/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021e6170 ov018_021e6170_usa_ConfigureSelectionPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawPromptWindowFrame target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
extern MemberCallbackRecord target_02207820[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), DrawPromptWindowFrame(u8 *),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), SetControlVisibility(u8 *, int);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_02207820[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ConfigureSelectionPrompt_021e6170(u8 *editor,
                                                            u8 *control) {
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SizePromptToText(editor, editor + 0x24fc,
                  GetMessageString(gMessageBank, 0x120000), 768, 1, 11, 12,
                  20);
  ConfigurePromptActions_02038290(editor, 0, panelCallback(85), panelCallback(39),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  if (*(short *)(editor + 0x26c2) != 3)
    DrawPromptWindowFrame(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  SetControlVisibility(editor + 0x4924, 0);
}
