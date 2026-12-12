/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteTransferModeSelection ov005_021ec0f0_usa_CompleteTransferModeSelection
#define SetTransferPromptCallback target_021fc004
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
#define ConfigureTransferTransition target_0220276c
#define MemCopyAsm target_020956d8
#define DoNothing_02027bb4 target_02027bb4
#define HideTransferPromptAndRestart target_021fbd50
#define gNoCallback target_020bfc00
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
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
extern int target_021a2bd8;
extern u8 *target_021a2bb8;
extern MemberCallbackRecord target_02205a48, target_02205a38, target_02205a30;
void MemCopyAsm(u8 *, u8 *, int), DoNothing_02027bb4(),
    HideTransferPromptAndRestart(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void CompleteTransferModeSelection(u8 *s) {
  if (ClearTransferPromptIfIdle(s) ||
      RouteTransferPrompt(s, target_02205a48, target_02204fa0[9]))
    return;
  if (target_021a2bd8 == 0)
    target_021a2b90[1] = 1;
  if (target_021a2bd8 == 1)
    target_021a2b90[2] = 1;
  SetTransferPromptCallback(s, 0, gNoCallback);
  s[0x264c] &= ~128;
  if (!target_021a2bd8) {
    MemCopyAsm(target_021a2b90 + 0x964, target_021a2bb8, 1536);
    ConfigureTransferTransition(s, target_02205a38, 1, 0, 1);
    SetTransferPromptCallback(s, 0, gNoCallback);
  } else {
    DoNothing_02027bb4();
    HideTransferPromptAndRestart(s, 0, target_02205a30, 1);
  }
}
