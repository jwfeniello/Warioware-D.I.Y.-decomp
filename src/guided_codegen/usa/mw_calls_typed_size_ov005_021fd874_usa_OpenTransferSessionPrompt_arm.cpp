/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferSessionPrompt ov005_021fd874_usa_OpenTransferSessionPrompt
#define ShowTransferMenuPrompt target_021fcb2c
#define IsTransferReceiveModeActive target_021ea9f4
#define ConfigureTransferPrompt target_021fff34
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define SetTransferPromptEnabled target_02201bec
#define RequestChannelTransition target_0201def8
#define SelectMatchingChannelPeer target_0201e050
#define ResetTransferPromptFields target_021fff00
#define ConfigurePromptWindow_02038600 target_02038600
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define UpdateTransferContextByte target_021ffffc
#define CompleteTransferModeSelection target_021ec0f0
#define StartAlternateTransferPromptAction target_021fc350
#define gNoCallback target_020bfc00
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
extern "C" {
extern u8 *target_021a2b34;
void SetTransferPromptEnabled(u8 *, int, int), RequestChannelTransition(u8 *),
    SelectMatchingChannelPeer(u8 *), ResetTransferPromptFields(u8 *),
    ConfigurePromptWindow_02038600(u8 *, MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" void OpenTransferSessionPrompt(u8 *s) {
  u8 *session = target_021a2b34;
  PlaySoundEffect(s + 0x4bb80, 38);
  SetTransferPromptEnabled(s, 1, 0);
  if (s[0x25a1]) {
    RequestChannelTransition(session);
    ConfigureTransferPrompt(s, 1, 0, target_02204fa0[193]);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[195];
    *(int *)(s + 0x2534) = 0;
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7004e), s + 0x28610,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[196];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038600(s, cb, gNoCallback);
  } else {
    ResetTransferPromptFields(s);
    SelectMatchingChannelPeer(session);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[199];
    *(int *)(s + 0x2534) = 0;
    u8 *window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70093), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[201];
    cb.encodedThisAdjustment -= 112;
    MemberCallbackRecord *const next = &cb;
    window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
    ConfigurePromptWindow_020386ec(s, window, *next);
  }
}
