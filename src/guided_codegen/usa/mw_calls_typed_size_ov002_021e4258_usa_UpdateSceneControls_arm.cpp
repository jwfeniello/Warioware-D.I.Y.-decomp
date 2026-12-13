/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveWithoutPlacingItem ov002_021e4258_usa_UpdateSceneControls
#define ResetMenuSoundState target_02005f8c
#define gEditLock target_021a2c24
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
/* data_020ca010: the sound system ResetMenuSoundState works on. */
extern u8 target_020ca010[];
extern u8 gEditLock[];
extern u8 gShopSteps[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int);
}

/* Press callback of a button that leaves the shop without placing the item
 * (step 105, probably the cancel of the shelf opened by an editor):
 * presses it, locks the scene control (flag21 bit 0 and
 * SCENE_CONTROL_LOCKED), fades out over 16 frames and then runs
 * CommitSceneSelection_021e4eac (SHOP_STEP_COMMIT_SELECTION_CLEAR); when
 * gEditLock is 2 the menu sound is reset. The table entry is read by byte
 * offset, as the matched code was compiled. */
extern "C" void LeaveWithoutPlacingItem(ShopScene *scene, int button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  scene->base.control.flag21 = 1;
  scene->base.control.flags |= SCENE_CONTROL_LOCKED;
  ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gShopSteps + SHOP_STEP_COMMIT_SELECTION_CLEAR * 8);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->fade.done = callback;
  }
  if (*(int *)(gEditLock) != 2)
    return;
  ResetMenuSoundState(target_020ca010, 16);
}
