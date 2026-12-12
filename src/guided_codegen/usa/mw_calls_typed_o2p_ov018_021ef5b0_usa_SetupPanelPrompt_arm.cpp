/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelPrompt_021ef5b0 ov018_021ef5b0_usa_SetupPanelPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220a244[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void SetupPanelPrompt_021ef5b0(u8 *editor, int mode) {
  ActivateButtonAndPlaySound(editor, mode, 0, 1, 0);
  SizePromptToText(editor, editor + 0x2514,
                  GetMessageString(gMessageBank, 0x160003), 544, 1, 11, 12,
                  20);
  ConfigurePromptActions_02038290(editor, 0, panelCallback(71), panelCallback(28),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  editor[0xa854] |= 0x80;
}
