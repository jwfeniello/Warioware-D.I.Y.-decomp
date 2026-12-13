/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelMakerImportAnimations ov012_021e50cc_usa_point_update
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern char *GetMessageString(void *bank, int message);
extern u8 gMessageBank[];
extern SceneCallback gMakerCallbacks[];
extern void SetAnimationActive(void *control, int active);
extern void MoveWidgetToAbsolutePositionAlt(void *control, int x, int y, int, int);
extern void RestartControlAnimation(void *control, int animation);
extern void ActivateButtonAndPlaySound(void *scene, void *button, int, int, int);
extern void DrawEditorPromptBackground(void *scene, void *image, char *text);

/* The animation chooser's back button: moves the capacity display back,
 * draws "Which of these do you want?" into the prompt picture, and closes
 * the scene's control with input locked; MAKER_CB_BACK_TO_IMPORT_PICKER
 * then shows the object picker again. */
void CancelMakerImportAnimations(MicrogameMaker *scene, MakerWidget *button)
{
  char *text;

  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  MoveWidgetToAbsolutePositionAlt(&scene->capacityList, 0, 0, 8, 4);
  SetAnimationActive(&scene->capacityList, 0);
  text = GetMessageString(gMessageBank, MAKER_MSG_PICK_ANIMATIONS);
  DrawEditorPromptBackground(scene, &scene->promptImage, text);
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  scene->base.control.flags |= MAKER_LOCKED;
  RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_CLOSE);
  {
    SceneCallback done = gMakerCallbacks[MAKER_CB_BACK_TO_IMPORT_PICKER];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.done = done;
  }
  return;
}
