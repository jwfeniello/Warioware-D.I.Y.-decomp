/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnumerateTransferEntries ov005_021ebdc4_usa_EnumerateTransferEntries
#define GetTransferContext_020263b8 target_020263b8
#define MI_CpuFill8 target_0209561c
#define ReadTransferQueryResults target_021ec2e0
#define Transfer_RequestOperationCEnabled target_020267d0
#define Transfer_IsNetworkEntryFlag1Set target_02026624
#define Transfer_ProcessWorkerEntry target_02026654
#define Transfer_SetWorkerCommand5 target_02026844
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2bd8;
extern u8 *target_021a2b90;
extern u8 ReadTransferQueryResults[], target_02203b5c[], target_022039f4[];
int GetTransferContext_020263b8(), Transfer_RequestOperationCEnabled(int, int),
    Transfer_IsNetworkEntryFlag1Set(int, unsigned), Transfer_ProcessWorkerEntry(int, unsigned);
void MI_CpuFill8(u8 *, int, int),
    Transfer_SetWorkerCommand5(int, u8 *, u8 *, int, u8 *, u8 *);
}
static int unavailable() { return Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0; }

extern "C" void EnumerateTransferEntries(u8 *s) {
  if (unavailable())
    return;
  int state = GetTransferContext_020263b8();
  if (!target_021a2bd8) {
    MI_CpuFill8(target_021a2b90 + 0x818, 0, 168);
    Transfer_SetWorkerCommand5(state, target_02203b5c, target_022039f4, 10,
                    ReadTransferQueryResults, s);
  } else {
    MI_CpuFill8(target_021a2b90 + 0x10f8, 0, 0x20d0);
    *(int *)(target_021a2b90 + 0x15dc8) = 0;
    *(int *)(target_021a2b90 + 0x10f4) = 0;
    for (unsigned i = 0; i < 50; i++) {
      int id = Transfer_IsNetworkEntryFlag1Set(state, i) ? Transfer_ProcessWorkerEntry(state, i) : 0;
      if (id > 0) {
        *(int *)((target_021a2b90 + 4 * (*(int *)(target_021a2b90 + 0x10f4))) +
                 0xf64) = id;
        *(int *)((target_021a2b90 + 4 * (*(int *)(target_021a2b90 + 0x10f4))) +
                 0x102c) = i;
        ++*(int *)(target_021a2b90 + 0x10f4);
      }
    }
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[344];
    return;
  }
  *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[343];
}
