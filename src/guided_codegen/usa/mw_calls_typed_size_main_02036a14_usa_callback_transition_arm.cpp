/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmPromptChoiceSecond main_02036a14_usa_callback_transition
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
// The confirm callbacks are C++ pointers to members of the receiver that
// take the prompt list and return whether to go on.
struct Receiver {};
typedef int (Receiver::*ConfirmCallback)(void *);
#define CONFIRM_CALLBACK(field) (*(ConfirmCallback *)&(field))
#define CONFIRM_RECEIVER(scene) ((Receiver *)(scene)->receiver)
extern "C" void SetControlVisibility(void *, int), PlaySoundEffect(void *, int);
// The scene as a C++ class with its control at 0x38 as second base: the
// static_cast below turns a step of the scene into a step of the control,
// lowering the stored adjustment by SCENE_CALLBACK_ADJUST.
struct SceneBytes {
  char prefix[0x38];
};
struct ControlBase {
  int field;
};
struct SceneClass : SceneBytes, ControlBase {};
typedef void (ControlBase::*ControlStep)();
typedef void (SceneClass::*SceneMemberStep)();

// SCENE_STEP_CONFIRM_SECOND, run the frame after the second choice button was
// pressed: calls confirmOther, and stays open when it returns 0; otherwise
// hides the choice buttons and promptControl and starts closing the window
// (SCENE_STEP_CLOSE_CHOICE_SECOND), playing sound PROMPT_SOUND_CHOSEN, then
// closeSound.
extern "C" void ConfirmPromptChoiceSecond(SceneBase *scene) {
  if (CONFIRM_CALLBACK(scene->confirmOther)) {
    if (!(CONFIRM_RECEIVER(scene)->*CONFIRM_CALLBACK(scene->confirmOther))(
            &scene->promptList))
      return;
  }
  SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_FIRST], 0);
  SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_SECOND], 0);
  SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_THIRD], 0);
  void *control = scene->promptControl;
  if (control)
    SetControlVisibility(control, 0);
  scene->promptList.timer = 0;
  *(ControlStep *)&scene->promptList.step =
      static_cast<ControlStep>(
          *(SceneMemberStep *)&gSceneSteps[SCENE_STEP_CLOSE_CHOICE_SECOND]);
  PlaySoundEffect(scene->sounds[0], PROMPT_SOUND_CHOSEN);
  PlaySoundEffect(scene->sounds[0], scene->closeSound);
}
