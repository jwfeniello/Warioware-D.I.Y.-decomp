/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecordMenuResult ov005_021e50d0_usa_RecordMenuResult
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define PlaySoundEffectAlt target_02005bb0
#define CommitSaveWithWorkerSync target_0202c25c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ResetTransferPromptFields target_021fff00
#define ConfigurePromptWindow_02038600 target_02038600
#define SetTransferPromptEnabled target_02201bec
#define SetTransferDialogText target_021fc71c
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
extern MemberCallbackRecord target_02206148, target_02205708;
extern unsigned target_021a59e8, target_021a59f0;
extern u8 gSaveManagerHigh[], gSaveManager[];
void ResetTransferPromptFields(u8 *),
    ConfigurePromptWindow_02038600(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    SetTransferPromptEnabled(u8 *, int, int), SetTransferDialogText(u8 *, int, int),
    PlaySoundEffectAlt(u8 *, int), CommitSaveWithWorkerSync(u8 *);
}

extern "C" void RecordMenuResult(u8 *s) {
  ConfigureTransferPrompt(s, 1, 1, target_02205fa0[41]);
  StartTransferPromptAction(s, target_02205708);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70096), s + 0x28610,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02205fa0[39];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  PlaySoundEffectAlt(s + 0x4bb80, 15);
  {
    unsigned maximum = 9999;
    unsigned *const counter = &target_021a59e8;
    unsigned next;
    next = ++*counter;
    if (next > maximum)
      *counter = maximum;
  }
  gSaveManagerHigh[0xb08] = 1;
  CommitSaveWithWorkerSync(gSaveManager);
}
