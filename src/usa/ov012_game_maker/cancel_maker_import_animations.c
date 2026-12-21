typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern char *GetMessageString(void *bank, int message);
extern u8 gMessageBank[];
extern SceneCallback gMakerCallbacks[];
extern void SetMotionReverse(void *control, int active);
extern void MoveDisplayObjectTo(void *control, int x, int y, int, int);
extern void StartMotionDelay(void *control, int animation);
extern void ShowButtonStateAndPlaySound(void *scene, void *button, int, int, int);
extern void DrawPromptTextLayer(void *scene, void *image, char *text);

/* The animation chooser's back button: moves the capacity display back,
 * draws "Which of these do you want?" into the prompt picture, and closes
 * the scene's control with input locked; MAKER_CB_BACK_TO_IMPORT_PICKER
 * then shows the object picker again. */
void CancelMakerImportAnimations(MicrogameMaker *scene, MakerWidget *button)
{
  char *text;

  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  MoveDisplayObjectTo(&scene->capacityList, 0, 0, 8, 4);
  SetMotionReverse(&scene->capacityList, 0);
  text = GetMessageString(gMessageBank, MAKER_MSG_PICK_ANIMATIONS);
  DrawPromptTextLayer(scene, &scene->promptImage, text);
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  scene->base.control.flags |= MAKER_LOCKED;
  StartMotionDelay(&scene->base.control, MAKER_ANIMATION_CLOSE);
  {
    SceneCallback done = gMakerCallbacks[MAKER_CB_BACK_TO_IMPORT_PICKER];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.done = done;
  }
  return;
}
