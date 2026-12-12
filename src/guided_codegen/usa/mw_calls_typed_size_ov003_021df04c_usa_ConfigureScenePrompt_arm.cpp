/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScenePrompt ov003_021df04c_usa_ConfigureScenePrompt
#define LoadSceneTilesWithAnimation target_021dfa00
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord LoadSceneTilesWithAnimation[];
extern u8 target_021a2760[];
int GetMessageString(u8 *, int);
void SetMenuMessageTextExpanded(u8 *, int);
}
extern "C" void ConfigureScenePrompt(u8 *scene,
                                                        u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = target_020bfc00;
  MemberCallbackRecord callback = LoadSceneTilesWithAnimation[8];
  callback.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(control + 0x5c) = callback;
  SetMenuMessageTextExpanded(scene + 0x23e8, GetMessageString(target_021a2760, 0x220000));
}
