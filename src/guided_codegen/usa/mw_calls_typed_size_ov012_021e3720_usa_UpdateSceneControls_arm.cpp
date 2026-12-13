/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerCopyCancelButton ov012_021e3720_usa_UpdateSceneControls
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gMakerCallbacks[];
void MoveWidgetToAbsolutePositionAlt(u8 *, short, int, unsigned short, u8);
void RestartControlAnimation(u8 *, int);
}
/* Callback table entry run when the scene's control animation ends
 * (byte offset 0x1E8). */
#define CALLBACK_AFTER_CLOSE (61 * 8)

/* Press handler: locks input and plays the scene control's closing
 * animation, with callback 61 at its end; clears bit 0 of the base's
 * first widget and moves the art list back to x 0. */
extern "C" void PressMakerCopyCancelButton(MicrogameMaker *scene,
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
  MAKER_BASE_WIDGET_FLAGS(scene) = (MAKER_BASE_WIDGET_FLAGS(scene) & ~MAKER_ACTIVE);
  MoveWidgetToAbsolutePositionAlt((u8 *)&scene->artList, 0, 0, 8, 4);
}
