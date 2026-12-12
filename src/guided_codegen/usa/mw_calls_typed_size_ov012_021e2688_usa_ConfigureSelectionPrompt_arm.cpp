/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021e2688 ov012_021e2688_usa_ConfigureSelectionPrompt
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int target_021a2ca8;
extern u8 gSaveManagerHigh[], target_020ca010[], target_021a2b66;
extern MemberCallbackRecord target_021ecd00[];
unsigned GetFreeObjectTileCount(int);

void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord);
}
extern "C" void ConfigureSelectionPrompt_021e2688(u8 *scene,
                                                            u8 *control) {
  if (*(short *)(scene + 0x296a) == 0 && target_021a2ca8 &&
      !GetFreeObjectTileCount(*(int *)(gSaveManagerHigh + 0xb2c))) {
    PlaySoundEffect(scene + 0x285c, 3);
    ShowSelectionPromptMessage(scene, 0xa0002, scene + 0x27e4, 608);
    MemberCallbackRecord callback = target_021ecd00[76];
    callback.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(scene, gNoCallback, callback);
  } else {
    ActivateButtonAndPlaySound(scene, control, 0, 1, 0);
    ShowControlWithParams(scene + 0x1e414, 2, 16, 1, 1);
    MemberCallbackRecord callback = target_021ecd00[75];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x1e4c8) = callback;
    ResetMenuSoundState(target_020ca010, 16);
    SetAnimationCallback(scene + 0xcca4, 0, gNoCallback);
    SetAnimationCallback(scene + 0xd05c, 0, gNoCallback);
    target_021a2b66 = 1;
  }
}
