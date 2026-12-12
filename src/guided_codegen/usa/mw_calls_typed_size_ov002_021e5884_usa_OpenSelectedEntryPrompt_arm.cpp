/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedEntryPrompt ov002_021e5884_usa_OpenSelectedEntryPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int target_021a2cc4;
extern u8 gMessageBank[];
void SetControlVisibility(u8 *, int), MoveControlToControl(u8 *, u8 *),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
}

extern "C" void OpenSelectedEntryPrompt(u8 *scene,
                                                           u8 *widget) {
  scene[88] &= ~128;
  *(MemberCallbackRecord *)(widget + 164) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  SetControlVisibility(scene + 0xcfe4, 1);
  MoveControlToControl(scene + 0xcfe4, scene + 0xb044 + target_021a2cc4 * 368);
  SizePromptToText(scene, scene + 0x2728,
                  GetMessageString(gMessageBank, 0x5005c), 768, 1, 11, 12,
                  20);
  ConfigurePromptWindow_02038514(scene, gNoCallback, gNoCallback);
}
