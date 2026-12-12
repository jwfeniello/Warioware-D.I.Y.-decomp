/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferResultNotice ov005_021f2710_usa_ShowTransferResultNotice
#define ShowTransferMenuPrompt target_021fcb2c
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define RestoreTransferState target_021e6ec4
#define CommitSaveWithWorkerSync target_0202c25c
#define GetCappedSceneCounter target_021f08d0
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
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
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205af0, target_02205ad8;
int ClearTransferPromptIfIdle(u8 *),
    RouteTransferPrompt(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void ConfigureTransferTransition(u8 *, MemberCallbackRecord, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}
extern "C" {
extern MemberCallbackRecord target_02205660;
extern unsigned target_021a59ec;
extern u8 target_021a4d24[], gSaveManagerHigh[], gSaveManager[];
void RestoreTransferState(u8 *), CommitSaveWithWorkerSync(u8 *);
int GetCappedSceneCounter(u8 *);
}

extern "C" void ShowTransferResultNotice(u8 *s) {
  if (ClearTransferPromptIfIdle(s) ||
      RouteTransferPrompt(s, target_02205660, target_02204fa0[215]))
    return;
  RestoreTransferState(s);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7004b), s + 0x28610,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[209];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  unsigned maximum = 9999;
  unsigned *const counter = &target_021a59ec;
  if (++*counter > maximum)
    *counter = maximum;
  target_021a4d24[0xd7f] = GetCappedSceneCounter(s);
  gSaveManagerHigh[0xb08] = 1;
  CommitSaveWithWorkerSync(gSaveManager);
}
