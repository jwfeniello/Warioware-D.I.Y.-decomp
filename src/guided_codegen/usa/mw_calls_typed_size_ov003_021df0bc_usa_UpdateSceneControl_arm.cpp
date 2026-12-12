/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControl ov003_021df0bc_usa_UpdateSceneControl
#define LoadSceneTilesWithAnimation target_021dfa00
#define SetControlVisibility target_0200ea20
#define SetMenuControlsVisibility target_020463c0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord LoadSceneTilesWithAnimation[];
void SetControlVisibility(u8 *, int), SetMenuControlsVisibility(u8 *, int, int, int);
}
extern "C" void UpdateSceneControl(u8 *scene, u8 *control) {
  SetControlVisibility(scene + 0x3658, ((unsigned)scene[0x24b4] << 28) >> 31);
  if (((unsigned)scene[0x24b4] << 29) >> 31) {
    SetMenuControlsVisibility(scene + 0x4874, 2, 16, -1);
    MemberCallbackRecord callback = LoadSceneTilesWithAnimation[10];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x4928) = callback;
    *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
  }
}
