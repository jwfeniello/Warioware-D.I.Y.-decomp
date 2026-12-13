/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerObjectNameButton ov012_021e2994_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gMakerCallbacks[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
/* Callback table entry run when the scene's control animation ends
 * (byte offset 0x240). */
#define CALLBACK_AFTER_CLOSE (72 * 8)

/* Press handler: locks input and plays the scene control's closing
 * animation, with callback 72 at its end; stops the capacity list's
 * animation. */
extern "C" void PressMakerObjectNameButton(MicrogameMaker *scene,
                                                       MakerWidget *control) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
  RestartControlAnimation((u8 *)&scene->base.control, MAKER_ANIMATION_CLOSE);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gMakerCallbacks + CALLBACK_AFTER_CLOSE);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->base.control.done = callback;
  }
  scene->base.control.flags = (scene->base.control.flags | MAKER_LOCKED);
  SetAnimationActive((u8 *)&scene->capacityList, 0);
}
