typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern SceneCallback gMakerCallbacks[];
void SetMotionReverse(void *control, int active);
void StartMotionDelay(void *control, int animation);
void ShowButtonStateAndPlaySound(void *scene, void *button, int, int, int);
}

/* The length picker's cancel button (lengthWidgets[LENGTH_BUTTON_CANCEL]):
 * the OK button's animation stops and the scene's control closes with
 * input locked (MAKER_CB_RESTORE_PANELS shows the panels again); the
 * choice goes back to the game's length and the picker's blink starts
 * over. */
extern "C" void CancelMakerGameLength(MicrogameMaker *scene, MakerWidget *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  SetMotionReverse(&scene->lengthWidgets[LENGTH_BUTTON_OK], 0);
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  scene->base.control.flags |= MAKER_LOCKED;
  StartMotionDelay(&scene->base.control, MAKER_ANIMATION_CLOSE);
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
