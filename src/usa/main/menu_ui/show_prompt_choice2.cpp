#include "wwdiy/menu_ui.h"
extern "C" {
extern SceneCallback gNoCallback;
void ShowPromptChoice(SceneBase *, SceneCallback, void *, SceneCallback,
                                    SceneCallback, SceneCallback, SceneCallback,
                                    SceneCallback, SceneCallback);
}

// Opens the two-button choice window (buttons 2 and 3,
// SCENE_STEP_OPEN_CHOICE_2) through ShowPromptChoice, with no
// third button.
extern "C" void ShowPromptChoice2(
    SceneBase *scene, void *control, SceneCallback onFirst,
    SceneCallback onSecond, SceneCallback onOpen,
    SceneCallback confirmFirst, SceneCallback confirmOther) {
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_CHOICE_2];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice(scene, opening, control, onFirst, onSecond, gNoCallback,
                                 onOpen, confirmFirst, confirmOther);
}
