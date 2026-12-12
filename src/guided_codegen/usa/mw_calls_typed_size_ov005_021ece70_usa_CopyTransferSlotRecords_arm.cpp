/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTransferSlotRecords ov005_021ece70_usa_CopyTransferSlotRecords
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define MemCopyAsm target_020956d8
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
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
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2bb8;
extern MemberCallbackRecord target_022059b0;
void MemCopyAsm(u8 *, u8 *, int);
}

extern "C" void CopyTransferSlotRecords(u8 *s) {
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 2; col++) {
      int slot = target_021a2b84 + target_021a2bc8 * 5;
      u8 *src = target_021a2b90 + 0x10f8 + slot * 168 + row * 56 + col * 28;
      u8 *dst = target_021a2b90 + 0x770 + row * 56 + col * 28;
      *dst = *src;
      *(int *)(dst + 4) = *(int *)(src + 4);
      *(int *)(dst + 8) = *(int *)(src + 8);
      *(int *)(dst + 12) = *(int *)(src + 12);
      *(int *)(dst + 16) = *(int *)(src + 16);
      *(int *)(dst + 20) = *(int *)(src + 20);
      *(int *)(dst + 24) = *(int *)(src + 24);
      slot = target_021a2b84 + target_021a2bc8 * 5;
      MemCopyAsm(target_021a2b90 + 0x31c8 + slot * 1536 + row * 512 +
                          col * 256,
                      target_021a2bb8 + row * 512 + col * 256, 256);
    }
  }
  ConfigureTransferTransition(s, target_022059b0, 1, 0, 1);
  SetTransferPromptCallback(s, 0, gNoCallback);
}
