/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestTransferRecordPage ov005_021ebf54_usa_RequestTransferRecordPage
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_RequestOperationCEnabled target_020267d0
#define ReadTransferPageResults target_021ec540
#define Transfer_SetConnectionCommandParams target_020268cc
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ReadTransferQueryResults target_021ec2e0
#define Transfer_IsNetworkEntryFlag1Set target_02026624
#define Transfer_ProcessWorkerEntry target_02026654
#define MI_CpuFill8 target_0209561c
#define Transfer_SetWorkerCommand5 target_02026844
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
extern "C" {
extern const int target_02203924;
extern u8 target_022082b0[], target_02208458[], ReadTransferPageResults[];
void Transfer_SetConnectionCommandParams(int, u8 *, u8 *, int, u8 *, u8 *, u8 *);
}

extern "C" void RequestTransferRecordPage(u8 *s) {
  int state = GetTransferContext_020263b8();
  int first = *(int *)(target_021a2b90 + 0x15dc8) * 5;
  int remaining = *(int *)(target_021a2b90 + 0x10f4) - first;
  int count = *(remaining < 5 ? &remaining : &target_02203924);
  if (count > 0) {
    *(u8 **)(target_021a2b90 + 2368) = target_022082b0;
    *(u8 **)(target_021a2b90 + 2372) = target_02208458;
    *(int *)(target_021a2b90 + 2376) = 0;
    *(int *)(target_021a2b90 + 2380) = 1;
    *(int *)(target_021a2b90 + 2384) = 0;
    *(int *)(target_021a2b90 + 2388) = 0;
    *(u8 **)(target_021a2b90 + 2392) = target_021a2b90 + 0xf64 + first * 4;
    *(int *)(target_021a2b90 + 2396) = count;
    *(int *)(target_021a2b90 + 2400) = 0;
    Transfer_SetConnectionCommandParams(state, target_02203b5c, target_022039f4, 10,
                    target_021a2b90 + 0x940, ReadTransferPageResults, s);
    ++*(int *)(target_021a2b90 + 0x15dc8);
  } else
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[207];
}
