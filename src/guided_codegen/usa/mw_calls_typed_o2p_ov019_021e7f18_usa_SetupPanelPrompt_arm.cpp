/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelPrompt_021e7f18 ov019_021e7f18_usa_SetupPanelPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
#define SetEditorPanelInputDisabled target_021e31d0
#define StopSoundHandle_02005be0 target_02005be0
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void SetEditorPanelInputDisabled(u8 *, int), StopSoundHandle_02005be0(u8 *, int),
    ResetEditorIdleTimer(u8 *);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220b5e0[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void SetupPanelPrompt_021e7f18(u8 *editor, int mode) {
  ActivateButtonAndPlaySound(editor, mode, 0, 1, 0);
  SetEditorPanelInputDisabled(editor, 1);
  StopSoundHandle_02005be0(editor + 0x29e0, 0);
  SizePromptToText(editor, editor + 0x29b0,
                  GetMessageString(gMessageBank, 0x140014), 640, 1, 11, 12,
                  20);
  ConfigurePromptActions_02038290(editor, 0, panelCallback(108), panelCallback(107),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  ResetEditorIdleTimer(editor);
}
