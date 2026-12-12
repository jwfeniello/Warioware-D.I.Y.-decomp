/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewTransferPair ov005_021eed24_usa_PreviewTransferPair
#define GetTransferRecordInPair target_021ed528
#define SetTransferDialogText target_021fc71c
#define ConfigureTransferSelectionBindings target_021f9d50
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define gNoCallback target_020bfc00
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
extern int target_021a2b80;
extern u8 *target_021a2bb8;
u8 *GetTransferRecordInPair(u8 *, int, int);
void SetTransferDialogText(u8 *, int, int),
    ConfigureTransferSelectionBindings(u8 *, int, int, int, int, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" void PreviewTransferPair(u8 *s, int first,
                                                       int second, int mode) {
  *(u8 **)(s + 0x39fa8) = 0;
  for (int i = 0; i < 2; i++) {
    if (*(int *)(GetTransferRecordInPair(s, target_021a2b80, i) + 8)) {
      int b = *(volatile int *)&target_021a2b80;
      u8 *p = target_021a2bb8;
      *(u8 **)(s + 0x39fa8) = p + b * 512 + i * 256;
      break;
    }
  }
  ConfigureTransferSelectionBindings(s, 1, first, second, mode, target_02204fa0[281],
                  gNoCallback, target_02204fa0[280], target_02205fa0[124],
                  target_02205fa0[122]);
  *(u8 **)(s + 0x39fa8) = 0;
  SetTransferDialogText(s, GetMessageString(gMessageBank, 0x70009), 0);
}
