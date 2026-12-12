/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferMode ov005_021ebba0_usa_SelectTransferMode
#define IsTransferReceiveModeActive target_021ea9f4
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define UpdateTransferContextByte target_021ffffc
#define CompleteTransferModeSelection target_021ec0f0
#define StartAlternateTransferPromptAction target_021fc350
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2bd8, target_021a2b80, target_021a2bd0;
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205a80;
void UpdateTransferContextByte(u8 *), CompleteTransferModeSelection(u8 *),
    StartAlternateTransferPromptAction(u8 *, MemberCallbackRecord);
int IsTransferReceiveModeActive(u8 *);
}

extern "C" void SelectTransferMode(u8 *s) {
  int mode = target_021a2bd8;
  if (mode == 0 || mode == 1) {
    s[0x25a0] = 0;
    mode = target_021a2bd8;
    target_021a2b80 = 0;
    target_021a2bd0 = 0;
    if ((mode == 0 && target_021a2b90[1]) ||
        (mode == 1 && target_021a2b90[2])) {
      UpdateTransferContextByte(s);
      CompleteTransferModeSelection(s);
    } else {
      StartAlternateTransferPromptAction(s, target_02205a80);
      u8 *window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
      ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70047), window,
                      s + 0x28b4c);
      MemberCallbackRecord cb = target_02204fa0[347];
      cb.encodedThisAdjustment -= 112;
      MemberCallbackRecord *const next = &cb;
      window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
      ConfigurePromptWindow_020386ec(s, window, *next);
      PlaySoundEffect(s + 0x4bb80, 38);
    }
  }
}
