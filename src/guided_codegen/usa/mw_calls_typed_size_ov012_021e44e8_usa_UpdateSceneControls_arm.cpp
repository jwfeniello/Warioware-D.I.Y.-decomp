/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelMakerGameLength ov012_021e44e8_usa_UpdateSceneControls
#define gSaveManagerHigh target_021cad24
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern SceneCallback gMakerCallbacks[];
void SetAnimationActive(void *control, int active);
void RestartControlAnimation(void *control, int animation);
void ActivateButtonAndPlaySound(void *scene, void *button, int, int, int);
}

/* The length picker's cancel button (lengthWidgets[LENGTH_BUTTON_CANCEL]):
 * the OK button's animation stops and the scene's control closes with
 * input locked (MAKER_CB_RESTORE_PANELS shows the panels again); the
 * choice goes back to the game's length and the picker's blink starts
 * over. */
extern "C" void CancelMakerGameLength(MicrogameMaker *scene, MakerWidget *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  SetAnimationActive(&scene->lengthWidgets[LENGTH_BUTTON_OK], 0);
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  scene->base.control.flags |= MAKER_LOCKED;
  RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_CLOSE);
  {
    SceneCallback done = gMakerCallbacks[MAKER_CB_RESTORE_PANELS];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.done = done;
  }
  scene->lengthChoice = (*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET))[MAKER_GAME_LENGTH];
  scene->lengthPicker.timer = 0;
  {
    SceneCallback step = gMakerCallbacks[MAKER_CB_LENGTH_BLINK_B];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    scene->lengthPicker.step = step;
  }
}
