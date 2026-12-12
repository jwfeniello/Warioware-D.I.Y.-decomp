/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuActionNotice ov005_02201700_usa_ShowMenuActionNotice
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define IsTransferReceiveModeActive target_021ea9f4
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ClearTransferContextFlags target_022003f0
#define PlaySoundEffectAlt target_02005bb0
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
extern u8 target_0219f010[];
void SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    ClearTransferContextFlags(u8 *), PlaySoundEffectAlt(u8 *, int);
int IsTransferReceiveModeActive(u8 *);
}

extern "C" void
ShowMenuActionNotice(u8 *s, MemberCallbackRecord action) {
  u8 *window = IsTransferReceiveModeActive(s) ? s + 0x278e0 : s + 0x27750;
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 3), window, s + 0x28b4c);
  MemberCallbackRecord cb = action;
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, window, cb);
  MemberCallbackRecord next = target_02205fa0[109];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(window + 0xb4) = next;
  PlaySoundEffect(s + 0x4bb88, 88);
  target_0219f010[0xd3] = 1;
}
