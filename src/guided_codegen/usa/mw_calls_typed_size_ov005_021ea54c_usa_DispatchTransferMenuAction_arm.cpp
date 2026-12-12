/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchTransferMenuAction ov005_021ea54c_usa_DispatchTransferMenuAction
#define QueueTransferPromptCallbacks target_022007c8
#define SetTransferPromptEnabled target_02201bec
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define HideTransferPromptAndRestart target_021fbd50
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback, target_02205a90,
    target_022057a0;
void QueueTransferPromptCallbacks(void *, MemberCallbackRecord, MemberCallbackRecord, int);
}
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02205bc8;
extern u8 target_020ca010[];
void SetTransferPromptEnabled(u8 *, int, int), ShowControlWithParams(u8 *, int, int, int, int),
    ResetMenuSoundState(u8 *, int),
    HideTransferPromptAndRestart(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void DispatchTransferMenuAction(u8 *s) {
  MemberCallbackRecord cb;
  switch (*(int *)(s + 0x25ec)) {
  case 0:
  case 1:
    SetTransferPromptEnabled(s, 1, 1);
    QueueTransferPromptCallbacks(s, target_02205bc8, target_02204fa0[388], 0);
    return;
  case 2: {
    *(int *)(s + 0x28868) = 48;
    ShowControlWithParams(s + 0x287a0, 2, 16, 8, 0);
    MemberCallbackRecord cb = target_02204fa0[387];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x28854) = cb;
    ResetMenuSoundState(target_020ca010, 16);
    return;
  }
  case 3:
    cb = target_02204fa0[386];
    break;
  default:
    return;
  }
  HideTransferPromptAndRestart(s, 0, *(MemberCallbackRecord *)&cb, 1);
}
