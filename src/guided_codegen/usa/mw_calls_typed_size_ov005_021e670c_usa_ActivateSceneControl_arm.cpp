/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSceneControl ov005_021e670c_usa_ActivateSceneControl
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ShowControlWithParams target_02012198
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord target_02205fa0[];
int MarkTransferPromptRequestAndCheckIdle(u8 *);
void target_021fcbf4(u8 *, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}
extern "C" void ActivateSceneControl(u8 *scene) {
  if (MarkTransferPromptRequestAndCheckIdle(scene) && scene[0x2551]) {
    target_021fcbf4(scene, 0, scene[0x25aa], *(int *)(scene + 0x25c8), -1);
    ShowControlWithParams(scene + 0x287a0, 1, 8, 1, 1);
    MemberCallbackRecord callback = target_02205fa0[1];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x28854) = callback;
    SetTransferPromptCallback(scene, 0, gNoCallback);
  }
}
