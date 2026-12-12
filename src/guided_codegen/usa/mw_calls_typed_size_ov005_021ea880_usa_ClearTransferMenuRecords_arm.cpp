/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferMenuRecords ov005_021ea880_usa_ClearTransferMenuRecords
#define MemFill32_0209561c target_0209561c
#define IsTransferReceiveModeActive target_021ea9f4
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define StartAlternateTransferPromptAction target_021fc350
#define InitializeTransferStateFields target_021dee44
#define SetTransferRecordCountMax100 target_021f0938
#define SetTransferRecordCountMax30 target_021f0a5c
#define ClearTransferRecordSlots target_021f0c44
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define UpdateTransferContextByte target_021ffffc
#define CompleteTransferModeSelection target_021ec0f0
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
extern "C" {
extern MemberCallbackRecord target_02205b90;
void InitializeTransferStateFields(u8 *), SetTransferRecordCountMax100(u8 *, int),
    SetTransferRecordCountMax30(u8 *, int), ClearTransferRecordSlots(u8 *),
    MemFill32_0209561c(u8 *, int, int);
}

extern "C" void ClearTransferMenuRecords(u8 *s) {
  InitializeTransferStateFields(target_021a2b90 + 0xf64);
  target_021a2b90[0x1041] = 0;
  target_021a2b90[0x1042] = 0;
  SetTransferRecordCountMax100(s, 0);
  SetTransferRecordCountMax30(s, 0);
  ClearTransferRecordSlots(s);
  *(int *)(target_021a2b90 + 0x1bc4) = 0;
  MemFill32_0209561c(target_021a2b90 + 0x1d58, 0, 28);
  MemFill32_0209561c(target_021a2b90 + 0x1d74, 0, 28);
  MemFill32_0209561c(target_021a2b90 + 0x1c78, 0, 221);
  StartAlternateTransferPromptAction(s, target_02205b90);
  u8 *window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70083), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[381];
  cb.encodedThisAdjustment -= 112;
  MemberCallbackRecord *const next = &cb;
  window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
  ConfigurePromptWindow_020386ec(s, window, *next);
  PlaySoundEffect(s + 0x4bb80, 38);
}
