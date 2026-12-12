/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTimedTransferPrompt ov005_02200e60_usa_AdvanceTimedTransferPrompt
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define GetTransferContext_020263b8 target_020263b8
#define UpdateTransferPromptChoice target_022004ac
#define Transfer_Call02021ae8 target_02026584
#define IsTransferWidgetActive target_02202b54
#define HideTransferPromptControls target_020387d4
#define PlaySoundEffectAlt target_02005bb0
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback;
extern u8 *target_021a2b90;
int MarkTransferPromptRequestAndCheckIdle(u8 *), GetTransferContext_020263b8(), UpdateTransferPromptChoice(u8 *, int, int),
    Transfer_Call02021ae8(int, int), IsTransferWidgetActive(u8 *);
void HideTransferPromptControls(u8 *), PlaySoundEffectAlt(u8 *, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void AdvanceTimedTransferPrompt(u8 *s) {
  if (!MarkTransferPromptRequestAndCheckIdle(s))
    return;
  int slot = GetTransferContext_020263b8();
  if (!*(int *)(target_021a2b90 + 8) && UpdateTransferPromptChoice(s, 0, 0)) {
    MemberCallbackRecord next = target_02204fa0[121];
    next.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = next;
    return;
  }
  if (*(int *)(s + 0x2534) < 60 || !Transfer_Call02021ae8(slot, 3))
    return;
  if (IsTransferWidgetActive(s)) {
    *(MemberCallbackRecord *)(s + 0x158) = gNoCallback;
    HideTransferPromptControls(s);
    PlaySoundEffectAlt(s + 0x4bb80, 15);
  }
  MemberCallbackRecord action = target_02204fa0[118];
  action.encodedThisAdjustment -= 112;
  SetTransferPromptCallback(s, 1, action);
}
